/*
 * Library volume type test program
 *
 * Copyright (C) 2010-2026, Joachim Metz <joachim.metz@gmail.com>
 *
 * Refer to AUTHORS for acknowledgements.
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU Lesser General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU Lesser General Public License
 * along with this program.  If not, see <https://www.gnu.org/licenses/>.
 */

#include <common.h>
#include <byte_stream.h>
#include <file_stream.h>
#include <memory.h>
#include <narrow_string.h>
#include <system_string.h>
#include <types.h>
#include <wide_string.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "fsext_test_functions.h"
#include "fsext_test_getopt.h"
#include "fsext_test_libbfio.h"
#include "fsext_test_libcerror.h"
#include "fsext_test_libfsext.h"
#include "fsext_test_macros.h"
#include "fsext_test_memory.h"

#include "../libfsext/libfsext_definitions.h"
#include "../libfsext/libfsext_volume.h"

#include "../libfsext/fsext_directory_entry.h"
#include "../libfsext/fsext_extents.h"
#include "../libfsext/fsext_group_descriptor.h"
#include "../libfsext/fsext_inode.h"
#include "../libfsext/fsext_superblock.h"

#define FSEXT_TEST_VOLUME_IMAGE_SIZE	16384

#if !defined( LIBFSEXT_HAVE_BFIO )

LIBFSEXT_EXTERN \
int libfsext_check_volume_signature_file_io_handle(
     libbfio_handle_t *file_io_handle,
     libcerror_error_t **error );

LIBFSEXT_EXTERN \
int libfsext_volume_open_file_io_handle(
     libfsext_volume_t *volume,
     libbfio_handle_t *file_io_handle,
     int access_flags,
     libfsext_error_t **error );

#endif /* !defined( LIBFSEXT_HAVE_BFIO ) */

#if defined( HAVE_WIDE_SYSTEM_CHARACTER ) && SIZEOF_WCHAR_T != 2 && SIZEOF_WCHAR_T != 4
#error Unsupported size of wchar_t
#endif

/* Define to make fsext_test_volume generate verbose output
#define FSEXT_TEST_VOLUME_VERBOSE
 */

/* Helper to write a single extent header and extent into an inode data_reference
 */
void fsext_test_volume_set_single_extent(
      uint8_t *data_reference,
      uint32_t physical_block_number )
{
	fsext_extents_header_ext4_t *header = (fsext_extents_header_ext4_t *) data_reference;
	fsext_extent_ext4_t *extent         = (fsext_extent_ext4_t *) &( data_reference[ 12 ] );

	byte_stream_copy_from_uint16_little_endian(
	 header->signature,
	 0xf30a );
	byte_stream_copy_from_uint16_little_endian(
	 header->number_of_extents,
	 1 );
	byte_stream_copy_from_uint16_little_endian(
	 header->maximum_number_of_extents,
	 4 );
	byte_stream_copy_from_uint16_little_endian(
	 header->depth,
	 0 );

	byte_stream_copy_from_uint32_little_endian(
	 extent->logical_block_number,
	 0 );
	byte_stream_copy_from_uint16_little_endian(
	 extent->number_of_blocks,
	 1 );
	byte_stream_copy_from_uint16_little_endian(
	 extent->physical_block_number_upper,
	 0 );
	byte_stream_copy_from_uint32_little_endian(
	 extent->physical_block_number_lower,
	 physical_block_number );
}

/* Helper to write a directory entry into a block
 */
void fsext_test_volume_write_directory_entry(
      uint8_t *block_data,
      size_t offset,
      uint32_t inode_number,
      uint16_t entry_size,
      const char *name,
      uint8_t name_size,
      uint8_t file_type )
{
	fsext_directory_entry_t *entry = (fsext_directory_entry_t *) &( block_data[ offset ] );

	byte_stream_copy_from_uint32_little_endian(
	 entry->inode_number,
	 inode_number );
	byte_stream_copy_from_uint16_little_endian(
	 entry->size,
	 entry_size );
	entry->name_size = name_size;
	entry->file_type = file_type;

	if( memory_copy(
	     &( block_data[ offset + 8 ] ),
	     name,
	     name_size ) == NULL )
	{
		return;
	}
}

/* Builds a 16 KiB in-memory ext4 image for standalone volume tests
 */
void fsext_test_volume_build_ext4_image(
      uint8_t *image_data )
{
	uint8_t uuid_data[ 16 ] = {
		0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08,
		0x09, 0x0a, 0x0b, 0x0c, 0x0d, 0x0e, 0x0f, 0x10 };

	fsext_group_descriptor_ext4_t *group_desc = NULL;
	fsext_inode_ext4_t *inode                 = NULL;
	fsext_superblock_ext2_t *superblock       = NULL;
	uint8_t *block_data                       = NULL;
	size_t inode_table_offset                 = 3 * 1024;

	if( memory_set(
	     image_data,
	     0,
	     FSEXT_TEST_VOLUME_IMAGE_SIZE ) == NULL )
	{
		return;
	}

	/* Block 1 (offset 1024): ext4 superblock
	 */
	superblock = (fsext_superblock_ext2_t *) &( image_data[ 1024 ] );

	byte_stream_copy_from_uint32_little_endian(
	 superblock->number_of_inodes,
	 16 );
	byte_stream_copy_from_uint32_little_endian(
	 superblock->number_of_blocks,
	 16 );
	byte_stream_copy_from_uint32_little_endian(
	 superblock->first_data_block_number,
	 1 );
	byte_stream_copy_from_uint32_little_endian(
	 superblock->block_size,
	 0 );
	byte_stream_copy_from_uint32_little_endian(
	 superblock->number_of_blocks_per_block_group,
	 16 );
	byte_stream_copy_from_uint32_little_endian(
	 superblock->number_of_inodes_per_block_group,
	 16 );
	byte_stream_copy_from_uint32_little_endian(
	 superblock->last_mount_time,
	 0x554769b4UL );
	byte_stream_copy_from_uint32_little_endian(
	 superblock->last_written_time,
	 0x554769b5UL );
	byte_stream_copy_from_uint16_little_endian(
	 superblock->signature,
	 0xef53 );
	byte_stream_copy_from_uint32_little_endian(
	 superblock->format_revision,
	 1 );
	byte_stream_copy_from_uint32_little_endian(
	 superblock->first_non_reserved_inode,
	 11 );
	byte_stream_copy_from_uint16_little_endian(
	 superblock->inode_size,
	 256 );
	byte_stream_copy_from_uint32_little_endian(
	 superblock->incompatible_features_flags,
	 0x00000042UL );
	if( memory_copy(
	     superblock->file_system_identifier,
	     uuid_data,
	     16 ) == NULL )
	{
		return;
	}
	if( memory_copy(
	     superblock->volume_label,
	     "test_ext4",
	     9 ) == NULL )
	{
		return;
	}
	if( memory_copy(
	     superblock->last_mount_path,
	     "/mnt/ext4",
	     9 ) == NULL )
	{
		return;
	}

	/* Block 2 (offset 2048): group descriptor 0
	 */
	group_desc = (fsext_group_descriptor_ext4_t *) &( image_data[ 2048 ] );

	byte_stream_copy_from_uint32_little_endian(
	 group_desc->inode_table_block_number_lower,
	 3 );

	/* Inode 2 (root directory)
	 */
	inode = (fsext_inode_ext4_t *) &( image_data[ inode_table_offset + ( 1 * 256 ) ] );

	byte_stream_copy_from_uint16_little_endian(
	 inode->file_mode,
	 0x41ed );
	byte_stream_copy_from_uint32_little_endian(
	 inode->data_size_lower,
	 1024 );
	byte_stream_copy_from_uint16_little_endian(
	 inode->links_count,
	 3 );
	byte_stream_copy_from_uint32_little_endian(
	 inode->number_of_blocks_lower,
	 2 );
	byte_stream_copy_from_uint32_little_endian(
	 inode->flags,
	 LIBFSEXT_INODE_FLAG_HAS_EXTENTS );
	byte_stream_copy_from_uint16_little_endian(
	 inode->extended_inode_size,
	 32 );
	fsext_test_volume_set_single_extent(
	 inode->data_reference,
	 7 );

	/* Inode 12 (regular file /file1)
	 */
	inode = (fsext_inode_ext4_t *) &( image_data[ inode_table_offset + ( 11 * 256 ) ] );

	byte_stream_copy_from_uint16_little_endian(
	 inode->file_mode,
	 0x81a4 );
	byte_stream_copy_from_uint32_little_endian(
	 inode->data_size_lower,
	 5 );
	byte_stream_copy_from_uint16_little_endian(
	 inode->links_count,
	 1 );
	byte_stream_copy_from_uint32_little_endian(
	 inode->number_of_blocks_lower,
	 2 );
	byte_stream_copy_from_uint32_little_endian(
	 inode->flags,
	 LIBFSEXT_INODE_FLAG_HAS_EXTENTS );
	byte_stream_copy_from_uint16_little_endian(
	 inode->extended_inode_size,
	 32 );
	fsext_test_volume_set_single_extent(
	 inode->data_reference,
	 8 );

	/* Inode 13 (subdirectory /dir1)
	 */
	inode = (fsext_inode_ext4_t *) &( image_data[ inode_table_offset + ( 12 * 256 ) ] );

	byte_stream_copy_from_uint16_little_endian(
	 inode->file_mode,
	 0x41ed );
	byte_stream_copy_from_uint32_little_endian(
	 inode->data_size_lower,
	 1024 );
	byte_stream_copy_from_uint16_little_endian(
	 inode->links_count,
	 2 );
	byte_stream_copy_from_uint32_little_endian(
	 inode->number_of_blocks_lower,
	 2 );
	byte_stream_copy_from_uint32_little_endian(
	 inode->flags,
	 LIBFSEXT_INODE_FLAG_HAS_EXTENTS );
	byte_stream_copy_from_uint16_little_endian(
	 inode->extended_inode_size,
	 32 );
	fsext_test_volume_set_single_extent(
	 inode->data_reference,
	 9 );

	/* Inode 14 (nested regular file /dir1/nested1)
	 */
	inode = (fsext_inode_ext4_t *) &( image_data[ inode_table_offset + ( 13 * 256 ) ] );

	byte_stream_copy_from_uint16_little_endian(
	 inode->file_mode,
	 0x81a4 );
	byte_stream_copy_from_uint32_little_endian(
	 inode->data_size_lower,
	 4 );
	byte_stream_copy_from_uint16_little_endian(
	 inode->links_count,
	 1 );
	byte_stream_copy_from_uint32_little_endian(
	 inode->number_of_blocks_lower,
	 2 );
	byte_stream_copy_from_uint32_little_endian(
	 inode->flags,
	 LIBFSEXT_INODE_FLAG_HAS_EXTENTS );
	byte_stream_copy_from_uint16_little_endian(
	 inode->extended_inode_size,
	 32 );
	fsext_test_volume_set_single_extent(
	 inode->data_reference,
	 10 );

	/* Block 7: root directory entries
	 */
	block_data = &( image_data[ 7 * 1024 ] );

	fsext_test_volume_write_directory_entry(
	 block_data,
	 0,
	 2,
	 12,
	 ".",
	 1,
	 2 );
	fsext_test_volume_write_directory_entry(
	 block_data,
	 12,
	 2,
	 12,
	 "..",
	 2,
	 2 );
	fsext_test_volume_write_directory_entry(
	 block_data,
	 24,
	 12,
	 16,
	 "file1",
	 5,
	 1 );
	fsext_test_volume_write_directory_entry(
	 block_data,
	 40,
	 13,
	 1024 - 40,
	 "dir1",
	 4,
	 2 );

	/* Block 8: /file1 data
	 */
	if( memory_copy(
	     &( image_data[ 8 * 1024 ] ),
	     "hello",
	     5 ) == NULL )
	{
		return;
	}

	/* Block 9: /dir1 directory entries
	 */
	block_data = &( image_data[ 9 * 1024 ] );

	fsext_test_volume_write_directory_entry(
	 block_data,
	 0,
	 13,
	 12,
	 ".",
	 1,
	 2 );
	fsext_test_volume_write_directory_entry(
	 block_data,
	 12,
	 2,
	 12,
	 "..",
	 2,
	 2 );
	fsext_test_volume_write_directory_entry(
	 block_data,
	 24,
	 14,
	 1024 - 24,
	 "nested1",
	 7,
	 1 );

	/* Block 10: /dir1/nested1 data
	 */
	if( memory_copy(
	     &( image_data[ 10 * 1024 ] ),
	     "nest",
	     4 ) == NULL )
	{
		return;
	}
}

/* Creates and opens a source volume
 * Returns 1 if successful or -1 on error
 */
int fsext_test_volume_open_source(
     libfsext_volume_t **volume,
     libbfio_handle_t *file_io_handle,
     libcerror_error_t **error )
{
	static char *function = "fsext_test_volume_open_source";
	int result            = 0;

	if( volume == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid volume.",
		 function );

		return( -1 );
	}
	if( file_io_handle == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid file IO handle.",
		 function );

		return( -1 );
	}
	if( libfsext_volume_initialize(
	     volume,
	     error ) != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_INITIALIZE_FAILED,
		 "%s: unable to initialize volume.",
		 function );

		goto on_error;
	}
	result = libfsext_volume_open_file_io_handle(
	          *volume,
	          file_io_handle,
	          LIBFSEXT_OPEN_READ,
	          error );

	if( result != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_IO,
		 LIBCERROR_IO_ERROR_OPEN_FAILED,
		 "%s: unable to open volume.",
		 function );

		goto on_error;
	}
	return( 1 );

on_error:
	if( *volume != NULL )
	{
		libfsext_volume_free(
		 volume,
		 NULL );
	}
	return( -1 );
}

/* Closes and frees a source volume
 * Returns 1 if successful or -1 on error
 */
int fsext_test_volume_close_source(
     libfsext_volume_t **volume,
     libcerror_error_t **error )
{
	static char *function = "fsext_test_volume_close_source";
	int result            = 0;

	if( volume == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid volume.",
		 function );

		return( -1 );
	}
	if( libfsext_volume_close(
	     *volume,
	     error ) != 0 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_IO,
		 LIBCERROR_IO_ERROR_CLOSE_FAILED,
		 "%s: unable to close volume.",
		 function );

		result = -1;
	}
	if( libfsext_volume_free(
	     volume,
	     error ) != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_FINALIZE_FAILED,
		 "%s: unable to free volume.",
		 function );

		result = -1;
	}
	return( result );
}

/* Tests the libfsext_volume_initialize function
 * Returns 1 if successful or 0 if not
 */
int fsext_test_volume_initialize(
     void )
{
	libcerror_error_t *error        = NULL;
	libfsext_volume_t *volume       = NULL;
	int result                      = 0;

#if defined( HAVE_FSEXT_TEST_MEMORY )
	int number_of_malloc_fail_tests = 1;
	int number_of_memset_fail_tests = 1;
	int test_number                 = 0;
#endif

	/* Test regular cases
	 */
	result = libfsext_volume_initialize(
	          &volume,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSEXT_TEST_ASSERT_IS_NOT_NULL(
	 "volume",
	 volume );

	FSEXT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsext_volume_free(
	          &volume,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSEXT_TEST_ASSERT_IS_NULL(
	 "volume",
	 volume );

	FSEXT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfsext_volume_initialize(
	          NULL,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSEXT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	volume = (libfsext_volume_t *) 0x12345678UL;

	result = libfsext_volume_initialize(
	          &volume,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSEXT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	volume = NULL;

#if defined( HAVE_FSEXT_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test libfsext_volume_initialize with malloc failing
		 */
		fsext_test_malloc_attempts_before_fail = test_number;

		result = libfsext_volume_initialize(
		          &volume,
		          &error );

		if( fsext_test_malloc_attempts_before_fail != -1 )
		{
			fsext_test_malloc_attempts_before_fail = -1;

			if( volume != NULL )
			{
				libfsext_volume_free(
				 &volume,
				 NULL );
			}
		}
		else
		{
			FSEXT_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			FSEXT_TEST_ASSERT_IS_NULL(
			 "volume",
			 volume );

			FSEXT_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
	for( test_number = 0;
	     test_number < number_of_memset_fail_tests;
	     test_number++ )
	{
		/* Test libfsext_volume_initialize with memset failing
		 */
		fsext_test_memset_attempts_before_fail = test_number;

		result = libfsext_volume_initialize(
		          &volume,
		          &error );

		if( fsext_test_memset_attempts_before_fail != -1 )
		{
			fsext_test_memset_attempts_before_fail = -1;

			if( volume != NULL )
			{
				libfsext_volume_free(
				 &volume,
				 NULL );
			}
		}
		else
		{
			FSEXT_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			FSEXT_TEST_ASSERT_IS_NULL(
			 "volume",
			 volume );

			FSEXT_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( HAVE_FSEXT_TEST_MEMORY ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( volume != NULL )
	{
		libfsext_volume_free(
		 &volume,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfsext_volume_free function
 * Returns 1 if successful or 0 if not
 */
int fsext_test_volume_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libfsext_volume_free(
	          NULL,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSEXT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libfsext_volume_open function
 * Returns 1 if successful or 0 if not
 */
int fsext_test_volume_open(
     const system_character_t *source )
{
	char narrow_source[ 256 ];

	libcerror_error_t *error  = NULL;
	libfsext_volume_t *volume = NULL;
	int result                = 0;

	/* Initialize test
	 */
	result = fsext_test_get_narrow_source(
	          source,
	          narrow_source,
	          256,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSEXT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsext_volume_initialize(
	          &volume,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSEXT_TEST_ASSERT_IS_NOT_NULL(
	 "volume",
	 volume );

	FSEXT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test open
	 */
	result = libfsext_volume_open(
	          volume,
	          narrow_source,
	          LIBFSEXT_OPEN_READ,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSEXT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfsext_volume_open(
	          NULL,
	          narrow_source,
	          LIBFSEXT_OPEN_READ,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSEXT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsext_volume_open(
	          volume,
	          NULL,
	          LIBFSEXT_OPEN_READ,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSEXT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsext_volume_open(
	          volume,
	          narrow_source,
	          -1,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSEXT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test open when already opened
	 */
	result = libfsext_volume_open(
	          volume,
	          narrow_source,
	          LIBFSEXT_OPEN_READ,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSEXT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	result = libfsext_volume_free(
	          &volume,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSEXT_TEST_ASSERT_IS_NULL(
	 "volume",
	 volume );

	FSEXT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( volume != NULL )
	{
		libfsext_volume_free(
		 &volume,
		 NULL );
	}
	return( 0 );
}

#if defined( HAVE_WIDE_CHARACTER_TYPE )

/* Tests the libfsext_volume_open_wide function
 * Returns 1 if successful or 0 if not
 */
int fsext_test_volume_open_wide(
     const system_character_t *source )
{
	wchar_t wide_source[ 256 ];

	libcerror_error_t *error  = NULL;
	libfsext_volume_t *volume = NULL;
	int result                = 0;

	/* Initialize test
	 */
	result = fsext_test_get_wide_source(
	          source,
	          wide_source,
	          256,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSEXT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsext_volume_initialize(
	          &volume,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSEXT_TEST_ASSERT_IS_NOT_NULL(
	 "volume",
	 volume );

	FSEXT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test open
	 */
	result = libfsext_volume_open_wide(
	          volume,
	          wide_source,
	          LIBFSEXT_OPEN_READ,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSEXT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfsext_volume_open_wide(
	          NULL,
	          wide_source,
	          LIBFSEXT_OPEN_READ,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSEXT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsext_volume_open_wide(
	          volume,
	          NULL,
	          LIBFSEXT_OPEN_READ,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSEXT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsext_volume_open_wide(
	          volume,
	          wide_source,
	          -1,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSEXT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test open when already opened
	 */
	result = libfsext_volume_open_wide(
	          volume,
	          wide_source,
	          LIBFSEXT_OPEN_READ,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSEXT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	result = libfsext_volume_free(
	          &volume,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSEXT_TEST_ASSERT_IS_NULL(
	 "volume",
	 volume );

	FSEXT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( volume != NULL )
	{
		libfsext_volume_free(
		 &volume,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

/* Tests the libfsext_volume_open_file_io_handle function
 * Returns 1 if successful or 0 if not
 */
int fsext_test_volume_open_file_io_handle(
     const system_character_t *source )
{
	libbfio_handle_t *file_io_handle = NULL;
	libcerror_error_t *error         = NULL;
	libfsext_volume_t *volume        = NULL;
	size_t string_length             = 0;
	int result                       = 0;

	FSEXT_TEST_ASSERT_IS_NOT_NULL(
	 "source",
	 source );

	/* Initialize test
	 */
	result = libbfio_file_initialize(
	          &file_io_handle,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSEXT_TEST_ASSERT_IS_NOT_NULL(
	 "file_io_handle",
	 file_io_handle );

	FSEXT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	string_length = system_string_length(
	                 source );

#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	result = libbfio_file_set_name_wide(
	          file_io_handle,
	          source,
	          string_length,
	          &error );
#else
	result = libbfio_file_set_name(
	          file_io_handle,
	          source,
	          string_length,
	          &error );
#endif
	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSEXT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsext_volume_initialize(
	          &volume,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSEXT_TEST_ASSERT_IS_NOT_NULL(
	 "volume",
	 volume );

	FSEXT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test open
	 */
	result = libfsext_volume_open_file_io_handle(
	          volume,
	          file_io_handle,
	          LIBFSEXT_OPEN_READ,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSEXT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfsext_volume_open_file_io_handle(
	          NULL,
	          file_io_handle,
	          LIBFSEXT_OPEN_READ,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSEXT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsext_volume_open_file_io_handle(
	          volume,
	          NULL,
	          LIBFSEXT_OPEN_READ,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSEXT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsext_volume_open_file_io_handle(
	          volume,
	          file_io_handle,
	          -1,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSEXT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test open when already opened
	 */
	result = libfsext_volume_open_file_io_handle(
	          volume,
	          file_io_handle,
	          LIBFSEXT_OPEN_READ,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSEXT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	result = libfsext_volume_free(
	          &volume,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSEXT_TEST_ASSERT_IS_NULL(
	 "volume",
	 volume );

	FSEXT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libbfio_handle_free(
	          &file_io_handle,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSEXT_TEST_ASSERT_IS_NULL(
	 "file_io_handle",
	 file_io_handle );

	FSEXT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( volume != NULL )
	{
		libfsext_volume_free(
		 &volume,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfsext_volume_close function
 * Returns 1 if successful or 0 if not
 */
int fsext_test_volume_close(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libfsext_volume_close(
	          NULL,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSEXT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libfsext_volume_open and libfsext_volume_close functions
 * Returns 1 if successful or 0 if not
 */
int fsext_test_volume_open_close(
     const system_character_t *source )
{
	libcerror_error_t *error  = NULL;
	libfsext_volume_t *volume = NULL;
	int result                = 0;

	/* Initialize test
	 */
	result = libfsext_volume_initialize(
	          &volume,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSEXT_TEST_ASSERT_IS_NOT_NULL(
	 "volume",
	 volume );

	FSEXT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test open and close
	 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	result = libfsext_volume_open_wide(
	          volume,
	          source,
	          LIBFSEXT_OPEN_READ,
	          &error );
#else
	result = libfsext_volume_open(
	          volume,
	          source,
	          LIBFSEXT_OPEN_READ,
	          &error );
#endif

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSEXT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsext_volume_close(
	          volume,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FSEXT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test open and close a second time to validate clean up on close
	 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	result = libfsext_volume_open_wide(
	          volume,
	          source,
	          LIBFSEXT_OPEN_READ,
	          &error );
#else
	result = libfsext_volume_open(
	          volume,
	          source,
	          LIBFSEXT_OPEN_READ,
	          &error );
#endif

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSEXT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsext_volume_close(
	          volume,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FSEXT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Clean up
	 */
	result = libfsext_volume_free(
	          &volume,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSEXT_TEST_ASSERT_IS_NULL(
	 "volume",
	 volume );

	FSEXT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( volume != NULL )
	{
		libfsext_volume_free(
		 &volume,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfsext_volume_signal_abort function
 * Returns 1 if successful or 0 if not
 */
int fsext_test_volume_signal_abort(
     libfsext_volume_t *volume )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = libfsext_volume_signal_abort(
	          volume,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSEXT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfsext_volume_signal_abort(
	          NULL,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSEXT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libfsext_volume_get_utf8_label_size function
 * Returns 1 if successful or 0 if not
 */
int fsext_test_volume_get_utf8_label_size(
     libfsext_volume_t *volume )
{
	libcerror_error_t *error = NULL;
	size_t utf8_label_size   = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = libfsext_volume_get_utf8_label_size(
	          volume,
	          &utf8_label_size,
	          &error );

	FSEXT_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSEXT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfsext_volume_get_utf8_label_size(
	          NULL,
	          &utf8_label_size,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSEXT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsext_volume_get_utf8_label_size(
	          volume,
	          NULL,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSEXT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libfsext_volume_get_utf8_label function
 * Returns 1 if successful or 0 if not
 */
int fsext_test_volume_get_utf8_label(
     libfsext_volume_t *volume )
{
	uint8_t utf8_label[ 512 ];

	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = libfsext_volume_get_utf8_label(
	          volume,
	          utf8_label,
	          512,
	          &error );

	FSEXT_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSEXT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfsext_volume_get_utf8_label(
	          NULL,
	          utf8_label,
	          512,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSEXT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsext_volume_get_utf8_label(
	          volume,
	          NULL,
	          512,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSEXT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsext_volume_get_utf8_label(
	          volume,
	          utf8_label,
	          0,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSEXT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsext_volume_get_utf8_label(
	          volume,
	          utf8_label,
	          (size_t) SSIZE_MAX + 1,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSEXT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libfsext_volume_get_utf16_label_size function
 * Returns 1 if successful or 0 if not
 */
int fsext_test_volume_get_utf16_label_size(
     libfsext_volume_t *volume )
{
	libcerror_error_t *error = NULL;
	size_t utf16_label_size  = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = libfsext_volume_get_utf16_label_size(
	          volume,
	          &utf16_label_size,
	          &error );

	FSEXT_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSEXT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfsext_volume_get_utf16_label_size(
	          NULL,
	          &utf16_label_size,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSEXT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsext_volume_get_utf16_label_size(
	          volume,
	          NULL,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSEXT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libfsext_volume_get_utf16_label function
 * Returns 1 if successful or 0 if not
 */
int fsext_test_volume_get_utf16_label(
     libfsext_volume_t *volume )
{
	uint16_t utf16_label[ 512 ];

	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = libfsext_volume_get_utf16_label(
	          volume,
	          utf16_label,
	          512,
	          &error );

	FSEXT_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSEXT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfsext_volume_get_utf16_label(
	          NULL,
	          utf16_label,
	          512,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSEXT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsext_volume_get_utf16_label(
	          volume,
	          NULL,
	          512,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSEXT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsext_volume_get_utf16_label(
	          volume,
	          utf16_label,
	          0,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSEXT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsext_volume_get_utf16_label(
	          volume,
	          utf16_label,
	          (size_t) SSIZE_MAX + 1,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSEXT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libfsext_volume_get_last_mount_time function
 * Returns 1 if successful or 0 if not
 */
int fsext_test_volume_get_last_mount_time(
     libfsext_volume_t *volume )
{
	libcerror_error_t *error = NULL;
	int32_t posix_time       = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = libfsext_volume_get_last_mount_time(
	          volume,
	          &posix_time,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSEXT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfsext_volume_get_last_mount_time(
	          NULL,
	          &posix_time,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSEXT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsext_volume_get_last_mount_time(
	          volume,
	          NULL,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSEXT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libfsext_volume_get_last_written_time function
 * Returns 1 if successful or 0 if not
 */
int fsext_test_volume_get_last_written_time(
     libfsext_volume_t *volume )
{
	libcerror_error_t *error = NULL;
	int32_t posix_time       = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = libfsext_volume_get_last_written_time(
	          volume,
	          &posix_time,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSEXT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfsext_volume_get_last_written_time(
	          NULL,
	          &posix_time,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSEXT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsext_volume_get_last_written_time(
	          volume,
	          NULL,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSEXT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libfsext_volume_get_root_directory function
 * Returns 1 if successful or 0 if not
 */
int fsext_test_volume_get_root_directory(
     libfsext_volume_t *volume )
{
	libcerror_error_t *error              = NULL;
	libfsext_file_entry_t *root_directory = 0;
	int result                            = 0;
	int root_directory_is_set             = 0;

	/* Test regular cases
	 */
	result = libfsext_volume_get_root_directory(
	          volume,
	          &root_directory,
	          &error );

	FSEXT_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSEXT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	root_directory_is_set = result;

	if( root_directory_is_set != 0 )
	{
		FSEXT_TEST_ASSERT_IS_NOT_NULL(
		 "root_directory",
		 root_directory );

		result = libfsext_file_entry_free(
		          &root_directory,
		          &error );

		FSEXT_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		FSEXT_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	/* Test error cases
	 */
	result = libfsext_volume_get_root_directory(
	          NULL,
	          &root_directory,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSEXT_TEST_ASSERT_IS_NULL(
	 "root_directory",
	 root_directory );

	FSEXT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	if( root_directory_is_set != 0 )
	{
		result = libfsext_volume_get_root_directory(
		          volume,
		          NULL,
		          &error );

		FSEXT_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		FSEXT_TEST_ASSERT_IS_NULL(
		 "root_directory",
		 root_directory );

		FSEXT_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests libfsext_volume_open_file_io_handle, close and open error cases with an in-memory image
 * Returns 1 if successful or 0 if not
 */
int fsext_test_volume_open_file_io_handle_in_memory(
     uint8_t *image_data,
     size_t image_data_size )
{
	libbfio_handle_t *file_io_handle = NULL;
	libcerror_error_t *error         = NULL;
	libfsext_volume_t *volume        = NULL;
	int result                       = 0;

	/* Initialize test
	 */
	result = fsext_test_open_file_io_handle(
	          &file_io_handle,
	          image_data,
	          image_data_size,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSEXT_TEST_ASSERT_IS_NOT_NULL(
	 "file_io_handle",
	 file_io_handle );

	FSEXT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsext_volume_initialize(
	          &volume,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSEXT_TEST_ASSERT_IS_NOT_NULL(
	 "volume",
	 volume );

	FSEXT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test open_file_io_handle and close twice
	 */
	result = libfsext_volume_open_file_io_handle(
	          volume,
	          file_io_handle,
	          LIBFSEXT_OPEN_READ,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSEXT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test open when already opened
	 */
	result = libfsext_volume_open_file_io_handle(
	          volume,
	          file_io_handle,
	          LIBFSEXT_OPEN_READ,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSEXT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test error cases
	 */
	result = libfsext_volume_open_file_io_handle(
	          NULL,
	          file_io_handle,
	          LIBFSEXT_OPEN_READ,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSEXT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsext_volume_open_file_io_handle(
	          volume,
	          NULL,
	          LIBFSEXT_OPEN_READ,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSEXT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsext_volume_open_file_io_handle(
	          volume,
	          file_io_handle,
	          -1,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSEXT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsext_volume_close(
	          volume,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FSEXT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test open and close error cases when closed
	 */
	result = libfsext_volume_close(
	          volume,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSEXT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsext_volume_open(
	          NULL,
	          "nonexistent",
	          LIBFSEXT_OPEN_READ,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSEXT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsext_volume_open(
	          volume,
	          NULL,
	          LIBFSEXT_OPEN_READ,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSEXT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsext_volume_open(
	          volume,
	          "nonexistent",
	          -1,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSEXT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#if defined( HAVE_WIDE_CHARACTER_TYPE )
	result = libfsext_volume_open_wide(
	          NULL,
	          L"nonexistent",
	          LIBFSEXT_OPEN_READ,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSEXT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsext_volume_open_wide(
	          volume,
	          NULL,
	          LIBFSEXT_OPEN_READ,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSEXT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsext_volume_open_wide(
	          volume,
	          L"nonexistent",
	          -1,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSEXT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );
#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

	/* Test reopening a second time
	 */
	result = libfsext_volume_open_file_io_handle(
	          volume,
	          file_io_handle,
	          LIBFSEXT_OPEN_READ,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSEXT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsext_volume_close(
	          volume,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FSEXT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Clean up
	 */
	result = libfsext_volume_free(
	          &volume,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSEXT_TEST_ASSERT_IS_NULL(
	 "volume",
	 volume );

	FSEXT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = fsext_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FSEXT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( volume != NULL )
	{
		libfsext_volume_free(
		 &volume,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	return( 0 );
}

#if defined( __GNUC__ ) && !defined( LIBFSEXT_DLL_IMPORT )

/* Tests the libfsext_internal_volume_open_read and read_block_groups functions
 * Returns 1 if successful or 0 if not
 */
int fsext_test_volume_read_block_groups(
     void )
{
	uint8_t image_data[ 32768 ];

	fsext_group_descriptor_ext2_t *group_desc = NULL;
	fsext_superblock_ext2_t *superblock       = NULL;
	libbfio_handle_t *file_io_handle          = NULL;
	libcerror_error_t *error                  = NULL;
	libfsext_volume_t *volume                 = NULL;
	void *memcpy_result                       = NULL;
	void *memset_result                       = NULL;
	int result                                = 0;

	/* Build a 2-block-group ext2 image with sparse superblock
	 */
	memset_result = memory_set(
	                 image_data,
	                 0,
	                 32768 );

	FSEXT_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	/* Block group 0 superblock at offset 1024 (block 1)
	 */
	superblock = (fsext_superblock_ext2_t *) &( image_data[ 1024 ] );

	byte_stream_copy_from_uint32_little_endian(
	 superblock->number_of_inodes,
	 32 );
	byte_stream_copy_from_uint32_little_endian(
	 superblock->number_of_blocks,
	 32 );
	byte_stream_copy_from_uint32_little_endian(
	 superblock->first_data_block_number,
	 1 );
	byte_stream_copy_from_uint32_little_endian(
	 superblock->block_size,
	 0 );
	byte_stream_copy_from_uint32_little_endian(
	 superblock->number_of_blocks_per_block_group,
	 16 );
	byte_stream_copy_from_uint32_little_endian(
	 superblock->number_of_inodes_per_block_group,
	 16 );
	byte_stream_copy_from_uint16_little_endian(
	 superblock->signature,
	 0xef53 );
	byte_stream_copy_from_uint32_little_endian(
	 superblock->format_revision,
	 1 );
	byte_stream_copy_from_uint32_little_endian(
	 superblock->first_non_reserved_inode,
	 11 );
	byte_stream_copy_from_uint16_little_endian(
	 superblock->inode_size,
	 128 );
	byte_stream_copy_from_uint32_little_endian(
	 superblock->read_only_compatible_features_flags,
	 LIBFSEXT_READ_ONLY_COMPATIBLE_FEATURES_FLAG_SPARSE_SUPERBLOCK );

	/* Primary group descriptor table at block 2 (offset 2048): 2 descriptors
	 */
	group_desc = (fsext_group_descriptor_ext2_t *) &( image_data[ 2048 ] );

	byte_stream_copy_from_uint32_little_endian(
	 group_desc->inode_table_block_number,
	 3 );

	group_desc = (fsext_group_descriptor_ext2_t *) &( image_data[ 2048 + 32 ] );

	byte_stream_copy_from_uint32_little_endian(
	 group_desc->inode_table_block_number,
	 19 );

	/* Block group 1 (offset 16384): backup superblock at offset 16384 + 1024
	 */
	memcpy_result = memory_copy(
	                 &( image_data[ 16384 + 1024 ] ),
	                 &( image_data[ 1024 ] ),
	                 1024 );

	FSEXT_TEST_ASSERT_IS_NOT_NULL(
	 "memcpy_result",
	 memcpy_result );

	memcpy_result = memory_copy(
	                 &( image_data[ 16384 + 2048 ] ),
	                 &( image_data[ 2048 ] ),
	                 64 );

	FSEXT_TEST_ASSERT_IS_NOT_NULL(
	 "memcpy_result",
	 memcpy_result );

	result = fsext_test_open_file_io_handle(
	          &file_io_handle,
	          image_data,
	          32768,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsext_volume_initialize(
	          &volume,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsext_volume_open_file_io_handle(
	          volume,
	          file_io_handle,
	          LIBFSEXT_OPEN_READ,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSEXT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfsext_internal_volume_open_read(
	          NULL,
	          file_io_handle,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSEXT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsext_internal_volume_read_block_groups(
	          NULL,
	          file_io_handle,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSEXT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsext_internal_volume_read_block_groups(
	          (libfsext_internal_volume_t *) volume,
	          file_io_handle,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSEXT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsext_volume_free(
	          &volume,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = fsext_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test with HAS_META_BLOCK_GROUPS enabled (32-byte descriptors) and invalid backup superblock
	 */
	byte_stream_copy_from_uint32_little_endian(
	 superblock->incompatible_features_flags,
	 LIBFSEXT_INCOMPATIBLE_FEATURES_FLAG_HAS_META_BLOCK_GROUPS );
	byte_stream_copy_from_uint32_little_endian(
	 superblock->first_metadata_block_group,
	 0 );
	byte_stream_copy_from_uint32_little_endian(
	 superblock->read_only_compatible_features_flags,
	 0 );
	image_data[ 16384 + 1080 ] = 0x00;
	image_data[ 16384 + 1081 ] = 0x00;

	result = fsext_test_open_file_io_handle(
	          &file_io_handle,
	          image_data,
	          32768,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsext_volume_initialize(
	          &volume,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsext_volume_open_file_io_handle(
	          volume,
	          file_io_handle,
	          LIBFSEXT_OPEN_READ,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSEXT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsext_volume_free(
	          &volume,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = fsext_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test with HAS_META_BLOCK_GROUPS + 64BIT_SUPPORT and overflow first_metadata_block_group
	 */
	byte_stream_copy_from_uint32_little_endian(
	 superblock->incompatible_features_flags,
	 LIBFSEXT_INCOMPATIBLE_FEATURES_FLAG_HAS_META_BLOCK_GROUPS | LIBFSEXT_INCOMPATIBLE_FEATURES_FLAG_64BIT_SUPPORT );
	byte_stream_copy_from_uint16_little_endian(
	 ( (fsext_superblock_ext4_t *) superblock )->group_descriptor_size,
	 64 );
	byte_stream_copy_from_uint32_little_endian(
	 superblock->first_metadata_block_group,
	 0xffffffffUL );

	result = fsext_test_open_file_io_handle(
	          &file_io_handle,
	          image_data,
	          32768,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsext_volume_initialize(
	          &volume,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsext_volume_open_file_io_handle(
	          volume,
	          file_io_handle,
	          LIBFSEXT_OPEN_READ,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSEXT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	result = libfsext_volume_free(
	          &volume,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = fsext_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( volume != NULL )
	{
		libfsext_volume_free(
		 &volume,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( __GNUC__ ) && !defined( LIBFSEXT_DLL_IMPORT ) */

/* Tests the libfsext_volume_get_format_version function
 * Returns 1 if successful or 0 if not
 */
int fsext_test_volume_get_format_version(
     libfsext_volume_t *volume )
{
	libcerror_error_t *error = NULL;
	uint8_t format_version   = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = libfsext_volume_get_format_version(
	          volume,
	          &format_version,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSEXT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfsext_volume_get_format_version(
	          NULL,
	          &format_version,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSEXT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsext_volume_get_format_version(
	          volume,
	          NULL,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSEXT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libfsext_volume_get_features_flags function
 * Returns 1 if successful or 0 if not
 */
int fsext_test_volume_get_features_flags(
     libfsext_volume_t *volume )
{
	libcerror_error_t *error                     = NULL;
	uint32_t compatible_features_flags           = 0;
	uint32_t incompatible_features_flags         = 0;
	uint32_t read_only_compatible_features_flags = 0;
	int result                                   = 0;

	/* Test regular cases
	 */
	result = libfsext_volume_get_features_flags(
	          volume,
	          &compatible_features_flags,
	          &incompatible_features_flags,
	          &read_only_compatible_features_flags,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSEXT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfsext_volume_get_features_flags(
	          NULL,
	          &compatible_features_flags,
	          &incompatible_features_flags,
	          &read_only_compatible_features_flags,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSEXT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsext_volume_get_features_flags(
	          volume,
	          NULL,
	          &incompatible_features_flags,
	          &read_only_compatible_features_flags,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSEXT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsext_volume_get_features_flags(
	          volume,
	          &compatible_features_flags,
	          NULL,
	          &read_only_compatible_features_flags,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSEXT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsext_volume_get_features_flags(
	          volume,
	          &compatible_features_flags,
	          &incompatible_features_flags,
	          NULL,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSEXT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libfsext_volume_get_identifier function
 * Returns 1 if successful or 0 if not
 */
int fsext_test_volume_get_identifier(
     libfsext_volume_t *volume )
{
	uint8_t uuid_data[ 16 ];

	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = libfsext_volume_get_identifier(
	          volume,
	          uuid_data,
	          16,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSEXT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfsext_volume_get_identifier(
	          NULL,
	          uuid_data,
	          16,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSEXT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsext_volume_get_identifier(
	          volume,
	          NULL,
	          16,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSEXT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsext_volume_get_identifier(
	          volume,
	          uuid_data,
	          0,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSEXT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libfsext_volume_get_utf8_last_mount_path_size function
 * Returns 1 if successful or 0 if not
 */
int fsext_test_volume_get_utf8_last_mount_path_size(
     libfsext_volume_t *volume )
{
	libcerror_error_t *error         = NULL;
	size_t utf8_last_mount_path_size = 0;
	int result                       = 0;

	/* Test regular cases
	 */
	result = libfsext_volume_get_utf8_last_mount_path_size(
	          volume,
	          &utf8_last_mount_path_size,
	          &error );

	FSEXT_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSEXT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfsext_volume_get_utf8_last_mount_path_size(
	          NULL,
	          &utf8_last_mount_path_size,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSEXT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsext_volume_get_utf8_last_mount_path_size(
	          volume,
	          NULL,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSEXT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libfsext_volume_get_utf8_last_mount_path function
 * Returns 1 if successful or 0 if not
 */
int fsext_test_volume_get_utf8_last_mount_path(
     libfsext_volume_t *volume )
{
	uint8_t utf8_last_mount_path[ 512 ];

	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = libfsext_volume_get_utf8_last_mount_path(
	          volume,
	          utf8_last_mount_path,
	          512,
	          &error );

	FSEXT_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSEXT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfsext_volume_get_utf8_last_mount_path(
	          NULL,
	          utf8_last_mount_path,
	          512,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSEXT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsext_volume_get_utf8_last_mount_path(
	          volume,
	          NULL,
	          512,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSEXT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsext_volume_get_utf8_last_mount_path(
	          volume,
	          utf8_last_mount_path,
	          0,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSEXT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsext_volume_get_utf8_last_mount_path(
	          volume,
	          utf8_last_mount_path,
	          (size_t) SSIZE_MAX + 1,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSEXT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libfsext_volume_get_utf16_last_mount_path_size function
 * Returns 1 if successful or 0 if not
 */
int fsext_test_volume_get_utf16_last_mount_path_size(
     libfsext_volume_t *volume )
{
	libcerror_error_t *error          = NULL;
	size_t utf16_last_mount_path_size = 0;
	int result                        = 0;

	/* Test regular cases
	 */
	result = libfsext_volume_get_utf16_last_mount_path_size(
	          volume,
	          &utf16_last_mount_path_size,
	          &error );

	FSEXT_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSEXT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfsext_volume_get_utf16_last_mount_path_size(
	          NULL,
	          &utf16_last_mount_path_size,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSEXT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsext_volume_get_utf16_last_mount_path_size(
	          volume,
	          NULL,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSEXT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libfsext_volume_get_utf16_last_mount_path function
 * Returns 1 if successful or 0 if not
 */
int fsext_test_volume_get_utf16_last_mount_path(
     libfsext_volume_t *volume )
{
	uint16_t utf16_last_mount_path[ 512 ];

	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = libfsext_volume_get_utf16_last_mount_path(
	          volume,
	          utf16_last_mount_path,
	          512,
	          &error );

	FSEXT_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSEXT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfsext_volume_get_utf16_last_mount_path(
	          NULL,
	          utf16_last_mount_path,
	          512,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSEXT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsext_volume_get_utf16_last_mount_path(
	          volume,
	          NULL,
	          512,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSEXT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsext_volume_get_utf16_last_mount_path(
	          volume,
	          utf16_last_mount_path,
	          0,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSEXT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsext_volume_get_utf16_last_mount_path(
	          volume,
	          utf16_last_mount_path,
	          (size_t) SSIZE_MAX + 1,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSEXT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libfsext_volume_get_number_of_file_entries function
 * Returns 1 if successful or 0 if not
 */
int fsext_test_volume_get_number_of_file_entries(
     libfsext_volume_t *volume )
{
	libcerror_error_t *error        = NULL;
	uint32_t number_of_file_entries = 0;
	int result                      = 0;

	/* Test regular cases
	 */
	result = libfsext_volume_get_number_of_file_entries(
	          volume,
	          &number_of_file_entries,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSEXT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfsext_volume_get_number_of_file_entries(
	          NULL,
	          &number_of_file_entries,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSEXT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsext_volume_get_number_of_file_entries(
	          volume,
	          NULL,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSEXT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libfsext_volume_get_file_entry_by_inode function
 * Returns 1 if successful or 0 if not
 */
int fsext_test_volume_get_file_entry_by_inode(
     libfsext_volume_t *volume )
{
	libcerror_error_t *error          = NULL;
	libfsext_file_entry_t *file_entry = NULL;
	int result                        = 0;

	/* Test regular cases
	 */
	result = libfsext_volume_get_file_entry_by_inode(
	          volume,
	          LIBFSEXT_INODE_NUMBER_ROOT_DIRECTORY,
	          &file_entry,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSEXT_TEST_ASSERT_IS_NOT_NULL(
	 "file_entry",
	 file_entry );

	FSEXT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsext_file_entry_free(
	          &file_entry,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSEXT_TEST_ASSERT_IS_NULL(
	 "file_entry",
	 file_entry );

	FSEXT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfsext_volume_get_file_entry_by_inode(
	          NULL,
	          LIBFSEXT_INODE_NUMBER_ROOT_DIRECTORY,
	          &file_entry,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSEXT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsext_volume_get_file_entry_by_inode(
	          volume,
	          LIBFSEXT_INODE_NUMBER_ROOT_DIRECTORY,
	          NULL,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSEXT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsext_volume_get_file_entry_by_inode(
	          volume,
	          0,
	          &file_entry,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSEXT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	file_entry = (libfsext_file_entry_t *) 0x12345678UL;

	result = libfsext_volume_get_file_entry_by_inode(
	          volume,
	          LIBFSEXT_INODE_NUMBER_ROOT_DIRECTORY,
	          &file_entry,
	          &error );

	file_entry = NULL;

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSEXT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( file_entry != NULL )
	{
		libfsext_file_entry_free(
		 &file_entry,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfsext_volume_get_file_entry_by_utf8_path function
 * Returns 1 if successful or 0 if not
 */
int fsext_test_volume_get_file_entry_by_utf8_path(
     libfsext_volume_t *volume,
     int is_in_memory_image )
{
	uint8_t nested_path[ 13 ] = {
		'/', 'd', 'i', 'r', '1', '/', 'n', 'e', 's', 't', 'e', 'd', '1' };
	uint8_t file_path[ 6 ]    = { '/', 'f', 'i', 'l', 'e', '1' };
	uint8_t missing_path[ 8 ] = { '/', 'm', 'i', 's', 's', 'i', 'n', 'g' };
	uint8_t root_path[ 1 ]    = { '/' };

	libcerror_error_t *error          = NULL;
	libfsext_file_entry_t *file_entry = NULL;
	uint32_t inode_number             = 0;
	int result                        = 0;

#if defined( HAVE_FSEXT_TEST_MEMORY )
	int test_number                   = 0;
#endif

	/* Test root path
	 */
	result = libfsext_volume_get_file_entry_by_utf8_path(
	          volume,
	          root_path,
	          1,
	          &file_entry,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSEXT_TEST_ASSERT_IS_NOT_NULL(
	 "file_entry",
	 file_entry );

	FSEXT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsext_file_entry_free(
	          &file_entry,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	if( is_in_memory_image != 0 )
	{
		result = libfsext_volume_get_file_entry_by_utf8_path(
		          volume,
		          file_path,
		          6,
		          &file_entry,
		          &error );

		FSEXT_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		FSEXT_TEST_ASSERT_IS_NOT_NULL(
		 "file_entry",
		 file_entry );

		FSEXT_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		result = libfsext_file_entry_get_inode_number(
		          file_entry,
		          &inode_number,
		          &error );

		FSEXT_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		FSEXT_TEST_ASSERT_EQUAL_UINT32(
		 "inode_number",
		 inode_number,
		 (uint32_t) 12 );

		result = libfsext_file_entry_free(
		          &file_entry,
		          &error );

		FSEXT_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libfsext_volume_get_file_entry_by_utf8_path(
		          volume,
		          nested_path,
		          13,
		          &file_entry,
		          &error );

		FSEXT_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		FSEXT_TEST_ASSERT_IS_NOT_NULL(
		 "file_entry",
		 file_entry );

		FSEXT_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		result = libfsext_file_entry_get_inode_number(
		          file_entry,
		          &inode_number,
		          &error );

		FSEXT_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		FSEXT_TEST_ASSERT_EQUAL_UINT32(
		 "inode_number",
		 inode_number,
		 (uint32_t) 14 );

		result = libfsext_file_entry_free(
		          &file_entry,
		          &error );

		FSEXT_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libfsext_volume_get_file_entry_by_utf8_path(
		          volume,
		          missing_path,
		          8,
		          &file_entry,
		          &error );

		FSEXT_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );

		FSEXT_TEST_ASSERT_IS_NULL(
		 "file_entry",
		 file_entry );

		FSEXT_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		/* Test trailing slash and path through non-directory
		 */
		result = libfsext_volume_get_file_entry_by_utf8_path(
		          volume,
		          (const uint8_t *) "/dir1/",
		          6,
		          &file_entry,
		          &error );

		FSEXT_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		FSEXT_TEST_ASSERT_IS_NOT_NULL(
		 "file_entry",
		 file_entry );

		result = libfsext_file_entry_free(
		          &file_entry,
		          &error );

		FSEXT_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

#if defined( HAVE_FSEXT_TEST_MEMORY )
		for( test_number = 0;
		     test_number < 6;
		     test_number++ )
		{
			fsext_test_malloc_attempts_before_fail = test_number;

			result = libfsext_volume_get_file_entry_by_utf8_path(
			          volume,
			          nested_path,
			          13,
			          &file_entry,
			          &error );

			if( fsext_test_malloc_attempts_before_fail != -1 )
			{
				fsext_test_malloc_attempts_before_fail = -1;

				if( file_entry != NULL )
				{
					libfsext_file_entry_free(
					 &file_entry,
					 NULL );
				}
			}
			else
			{
				FSEXT_TEST_ASSERT_EQUAL_INT(
				 "result",
				 result,
				 -1 );

				FSEXT_TEST_ASSERT_IS_NOT_NULL(
				 "error",
				 error );

				libcerror_error_free(
				 &error );
			}
		}
#endif /* defined( HAVE_FSEXT_TEST_MEMORY ) */

		result = libfsext_volume_get_file_entry_by_utf8_path(
		          volume,
		          (const uint8_t *) "/file1/sub",
		          10,
		          &file_entry,
		          &error );

		FSEXT_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		FSEXT_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );

		result = libfsext_volume_get_file_entry_by_utf8_path(
		          volume,
		          (const uint8_t *) "file1",
		          5,
		          &file_entry,
		          &error );

		FSEXT_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		FSEXT_TEST_ASSERT_IS_NOT_NULL(
		 "file_entry",
		 file_entry );

		result = libfsext_file_entry_free(
		          &file_entry,
		          &error );

		FSEXT_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libfsext_volume_get_file_entry_by_utf8_path(
		          volume,
		          (const uint8_t *) "",
		          0,
		          &file_entry,
		          &error );

		FSEXT_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		FSEXT_TEST_ASSERT_IS_NOT_NULL(
		 "file_entry",
		 file_entry );

		result = libfsext_file_entry_free(
		          &file_entry,
		          &error );

		FSEXT_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );
	}
	/* Test error cases
	 */
	result = libfsext_volume_get_file_entry_by_utf8_path(
	          NULL,
	          root_path,
	          1,
	          &file_entry,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSEXT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsext_volume_get_file_entry_by_utf8_path(
	          volume,
	          NULL,
	          1,
	          &file_entry,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSEXT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsext_volume_get_file_entry_by_utf8_path(
	          volume,
	          root_path,
	          (size_t) SSIZE_MAX + 1,
	          &file_entry,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSEXT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsext_volume_get_file_entry_by_utf8_path(
	          volume,
	          root_path,
	          1,
	          NULL,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSEXT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	file_entry = (libfsext_file_entry_t *) 0x12345678UL;

	result = libfsext_volume_get_file_entry_by_utf8_path(
	          volume,
	          root_path,
	          1,
	          &file_entry,
	          &error );

	file_entry = NULL;

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSEXT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( file_entry != NULL )
	{
		libfsext_file_entry_free(
		 &file_entry,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfsext_volume_get_file_entry_by_utf16_path function
 * Returns 1 if successful or 0 if not
 */
int fsext_test_volume_get_file_entry_by_utf16_path(
     libfsext_volume_t *volume,
     int is_in_memory_image )
{
	uint16_t nested_path[ 13 ] = {
		'/', 'd', 'i', 'r', '1', '/', 'n', 'e', 's', 't', 'e', 'd', '1' };
	uint16_t file_path[ 6 ]    = { '/', 'f', 'i', 'l', 'e', '1' };
	uint16_t missing_path[ 8 ] = { '/', 'm', 'i', 's', 's', 'i', 'n', 'g' };
	uint16_t root_path[ 1 ]    = { '/' };

	libcerror_error_t *error          = NULL;
	libfsext_file_entry_t *file_entry = NULL;
	uint32_t inode_number             = 0;
	int result                        = 0;

#if defined( HAVE_FSEXT_TEST_MEMORY )
	int test_number                   = 0;
#endif

	/* Test root path
	 */
	result = libfsext_volume_get_file_entry_by_utf16_path(
	          volume,
	          root_path,
	          1,
	          &file_entry,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSEXT_TEST_ASSERT_IS_NOT_NULL(
	 "file_entry",
	 file_entry );

	FSEXT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsext_file_entry_free(
	          &file_entry,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	if( is_in_memory_image != 0 )
	{
		result = libfsext_volume_get_file_entry_by_utf16_path(
		          volume,
		          file_path,
		          6,
		          &file_entry,
		          &error );

		FSEXT_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		FSEXT_TEST_ASSERT_IS_NOT_NULL(
		 "file_entry",
		 file_entry );

		FSEXT_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		result = libfsext_file_entry_get_inode_number(
		          file_entry,
		          &inode_number,
		          &error );

		FSEXT_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		FSEXT_TEST_ASSERT_EQUAL_UINT32(
		 "inode_number",
		 inode_number,
		 (uint32_t) 12 );

		result = libfsext_file_entry_free(
		          &file_entry,
		          &error );

		FSEXT_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libfsext_volume_get_file_entry_by_utf16_path(
		          volume,
		          nested_path,
		          13,
		          &file_entry,
		          &error );

		FSEXT_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		FSEXT_TEST_ASSERT_IS_NOT_NULL(
		 "file_entry",
		 file_entry );

		FSEXT_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		result = libfsext_file_entry_get_inode_number(
		          file_entry,
		          &inode_number,
		          &error );

		FSEXT_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		FSEXT_TEST_ASSERT_EQUAL_UINT32(
		 "inode_number",
		 inode_number,
		 (uint32_t) 14 );

		result = libfsext_file_entry_free(
		          &file_entry,
		          &error );

		FSEXT_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libfsext_volume_get_file_entry_by_utf16_path(
		          volume,
		          missing_path,
		          8,
		          &file_entry,
		          &error );

		FSEXT_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );

		FSEXT_TEST_ASSERT_IS_NULL(
		 "file_entry",
		 file_entry );

		FSEXT_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		/* Test trailing slash and relative/empty path
		 */
		result = libfsext_volume_get_file_entry_by_utf16_path(
		          volume,
		          nested_path,
		          6,
		          &file_entry,
		          &error );

		FSEXT_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		FSEXT_TEST_ASSERT_IS_NOT_NULL(
		 "file_entry",
		 file_entry );

		result = libfsext_file_entry_free(
		          &file_entry,
		          &error );

		FSEXT_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

#if defined( HAVE_FSEXT_TEST_MEMORY )
		for( test_number = 0;
		     test_number < 6;
		     test_number++ )
		{
			fsext_test_malloc_attempts_before_fail = test_number;

			result = libfsext_volume_get_file_entry_by_utf16_path(
			          volume,
			          nested_path,
			          13,
			          &file_entry,
			          &error );

			if( fsext_test_malloc_attempts_before_fail != -1 )
			{
				fsext_test_malloc_attempts_before_fail = -1;

				if( file_entry != NULL )
				{
					libfsext_file_entry_free(
					 &file_entry,
					 NULL );
				}
			}
			else
			{
				FSEXT_TEST_ASSERT_EQUAL_INT(
				 "result",
				 result,
				 -1 );

				FSEXT_TEST_ASSERT_IS_NOT_NULL(
				 "error",
				 error );

				libcerror_error_free(
				 &error );
			}
		}
#endif /* defined( HAVE_FSEXT_TEST_MEMORY ) */

		result = libfsext_volume_get_file_entry_by_utf16_path(
		          volume,
		          &( file_path[ 1 ] ),
		          5,
		          &file_entry,
		          &error );

		FSEXT_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		FSEXT_TEST_ASSERT_IS_NOT_NULL(
		 "file_entry",
		 file_entry );

		result = libfsext_file_entry_free(
		          &file_entry,
		          &error );

		FSEXT_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libfsext_volume_get_file_entry_by_utf16_path(
		          volume,
		          root_path,
		          0,
		          &file_entry,
		          &error );

		FSEXT_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		FSEXT_TEST_ASSERT_IS_NOT_NULL(
		 "file_entry",
		 file_entry );

		result = libfsext_file_entry_free(
		          &file_entry,
		          &error );

		FSEXT_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );
	}
	/* Test error cases
	 */
	result = libfsext_volume_get_file_entry_by_utf16_path(
	          NULL,
	          root_path,
	          1,
	          &file_entry,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSEXT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsext_volume_get_file_entry_by_utf16_path(
	          volume,
	          NULL,
	          1,
	          &file_entry,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSEXT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsext_volume_get_file_entry_by_utf16_path(
	          volume,
	          root_path,
	          (size_t) SSIZE_MAX + 1,
	          &file_entry,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSEXT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsext_volume_get_file_entry_by_utf16_path(
	          volume,
	          root_path,
	          1,
	          NULL,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSEXT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	file_entry = (libfsext_file_entry_t *) 0x12345678UL;

	result = libfsext_volume_get_file_entry_by_utf16_path(
	          volume,
	          root_path,
	          1,
	          &file_entry,
	          &error );

	file_entry = NULL;

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSEXT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( file_entry != NULL )
	{
		libfsext_file_entry_free(
		 &file_entry,
		 NULL );
	}
	return( 0 );
}

/* Tests volume getter error cases on an unopened volume and memory failures
 * Returns 1 if successful or 0 if not
 */
int fsext_test_volume_unopened_getters(
     uint8_t *image_data,
     size_t image_data_size )
{
	uint8_t identifier[ 16 ];
	uint8_t utf8_string[ 64 ];
	uint16_t utf16_string[ 64 ];
	uint8_t root_utf8_path[ 1 ]    = { '/' };
	uint16_t root_utf16_path[ 1 ]  = { '/' };

	libbfio_handle_t *file_io_handle  = NULL;
	libcerror_error_t *error          = NULL;
	libfsext_file_entry_t *file_entry = NULL;
	libfsext_volume_t *volume         = NULL;
	size_t string_size                = 0;
	uint32_t value_32bit              = 0;
	int32_t posix_time                = 0;
	uint8_t format_version            = 0;
	int result                        = 0;

#if defined( HAVE_FSEXT_TEST_MEMORY )
	int test_number                   = 0;
#endif

	result = libfsext_volume_initialize(
	          &volume,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsext_volume_get_format_version(
	          volume,
	          &format_version,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSEXT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsext_volume_get_features_flags(
	          volume,
	          &value_32bit,
	          &value_32bit,
	          &value_32bit,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsext_volume_get_identifier(
	          volume,
	          identifier,
	          16,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsext_volume_get_utf8_label_size(
	          volume,
	          &string_size,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSEXT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsext_volume_get_utf8_label(
	          volume,
	          utf8_string,
	          64,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSEXT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsext_volume_get_utf16_label_size(
	          volume,
	          &string_size,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSEXT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsext_volume_get_utf16_label(
	          volume,
	          utf16_string,
	          64,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSEXT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsext_volume_get_utf8_last_mount_path_size(
	          volume,
	          &string_size,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSEXT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsext_volume_get_utf8_last_mount_path(
	          volume,
	          utf8_string,
	          64,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSEXT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsext_volume_get_utf16_last_mount_path_size(
	          volume,
	          &string_size,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSEXT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsext_volume_get_utf16_last_mount_path(
	          volume,
	          utf16_string,
	          64,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSEXT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsext_volume_get_last_mount_time(
	          volume,
	          &posix_time,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsext_volume_get_last_written_time(
	          volume,
	          &posix_time,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsext_volume_get_number_of_file_entries(
	          volume,
	          &value_32bit,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsext_volume_get_root_directory(
	          volume,
	          &file_entry,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsext_volume_get_file_entry_by_inode(
	          volume,
	          2,
	          &file_entry,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsext_volume_get_file_entry_by_utf8_path(
	          volume,
	          root_utf8_path,
	          1,
	          &file_entry,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsext_volume_get_file_entry_by_utf16_path(
	          volume,
	          root_utf16_path,
	          1,
	          &file_entry,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

#if defined( HAVE_FSEXT_TEST_MEMORY )
	result = fsext_test_open_file_io_handle(
	          &file_io_handle,
	          image_data,
	          image_data_size,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	for( test_number = 0;
	     test_number < 12;
	     test_number++ )
	{
		fsext_test_malloc_attempts_before_fail = test_number;

		result = libfsext_volume_open_file_io_handle(
		          volume,
		          file_io_handle,
		          LIBFSEXT_OPEN_READ,
		          &error );

		if( fsext_test_malloc_attempts_before_fail != -1 )
		{
			fsext_test_malloc_attempts_before_fail = -1;

			if( result == 1 )
			{
				libfsext_volume_close(
				 volume,
				 NULL );
			}
		}
		else
		{
			FSEXT_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			FSEXT_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
	result = libfsext_volume_open_file_io_handle(
	          volume,
	          file_io_handle,
	          LIBFSEXT_OPEN_READ,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	for( test_number = 0;
	     test_number < 4;
	     test_number++ )
	{
		fsext_test_malloc_attempts_before_fail = test_number;

		result = libfsext_volume_get_root_directory(
		          volume,
		          &file_entry,
		          &error );

		if( fsext_test_malloc_attempts_before_fail != -1 )
		{
			fsext_test_malloc_attempts_before_fail = -1;

			if( file_entry != NULL )
			{
				libfsext_file_entry_free(
				 &file_entry,
				 NULL );
			}
		}
		else
		{
			FSEXT_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			libcerror_error_free(
			 &error );
		}
	}
	for( test_number = 0;
	     test_number < 4;
	     test_number++ )
	{
		fsext_test_malloc_attempts_before_fail = test_number;

		result = libfsext_volume_get_file_entry_by_inode(
		          volume,
		          12,
		          &file_entry,
		          &error );

		if( fsext_test_malloc_attempts_before_fail != -1 )
		{
			fsext_test_malloc_attempts_before_fail = -1;

			if( file_entry != NULL )
			{
				libfsext_file_entry_free(
				 &file_entry,
				 NULL );
			}
		}
		else
		{
			FSEXT_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			libcerror_error_free(
			 &error );
		}
	}
	result = libfsext_volume_close(
	          volume,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = fsext_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );
#endif /* defined( HAVE_FSEXT_TEST_MEMORY ) */

	result = libfsext_volume_free(
	          &volume,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( file_entry != NULL )
	{
		libfsext_file_entry_free(
		 &file_entry,
		 NULL );
	}
	if( volume != NULL )
	{
		libfsext_volume_free(
		 &volume,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	return( 0 );
}

/* The main program
 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
int wmain(
     int argc,
     wchar_t * const argv[] )
#else
int main(
     int argc,
     char * const argv[] )
#endif
{
	uint8_t image_data[ FSEXT_TEST_VOLUME_IMAGE_SIZE ];

	libbfio_handle_t *file_io_handle  = NULL;
	FILE *temp_file_stream            = NULL;
	libcerror_error_t *error          = NULL;
	libfsext_volume_t *volume         = NULL;
	system_character_t *option_offset = NULL;
	system_character_t *source        = NULL;
	system_integer_t option           = 0;
	size_t string_length              = 0;
	size_t write_count                = 0;
	off64_t volume_offset             = 0;
	int has_temp_file                 = 0;
	int is_in_memory_image            = 0;
	int result                        = 0;

	while( ( option = fsext_test_getopt(
	                   argc,
	                   argv,
	                   _SYSTEM_STRING( "o:" ) ) ) != (system_integer_t) -1 )
	{
		switch( option )
		{
			case (system_integer_t) '?':
			default:
				fprintf(
				 stderr,
				 "Invalid argument: %" PRIs_SYSTEM ".\n",
				 argv[ optind - 1 ] );

				return( EXIT_FAILURE );

			case (system_integer_t) 'o':
				option_offset = optarg;

				break;
		}
	}
	if( optind < argc )
	{
		source = argv[ optind ];
	}
	if( option_offset != NULL )
	{
		string_length = system_string_length(
		                 option_offset );

		result = fsext_test_system_string_copy_from_64_bit_in_decimal(
		          option_offset,
		          string_length + 1,
		          (uint64_t *) &volume_offset,
		          &error );

		FSEXT_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		FSEXT_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
#if defined( HAVE_DEBUG_OUTPUT ) && defined( FSEXT_TEST_VOLUME_VERBOSE )
	libfsext_notify_set_verbose(
	 1 );
	libfsext_notify_set_stream(
	 stderr,
	 NULL );
#endif

	FSEXT_TEST_RUN(
	 "libfsext_volume_initialize",
	 fsext_test_volume_initialize );

	FSEXT_TEST_RUN(
	 "libfsext_volume_free",
	 fsext_test_volume_free );

	FSEXT_TEST_RUN(
	 "libfsext_volume_close",
	 fsext_test_volume_close );

#if !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 )
	if( source != NULL )
	{
		result = libbfio_file_range_initialize(
		          &file_io_handle,
		          &error );

		FSEXT_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		FSEXT_TEST_ASSERT_IS_NOT_NULL(
		 "file_io_handle",
		 file_io_handle );

		FSEXT_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		string_length = system_string_length(
		                 source );

#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
		result = libbfio_file_range_set_name_wide(
		          file_io_handle,
		          source,
		          string_length,
		          &error );
#else
		result = libbfio_file_range_set_name(
		          file_io_handle,
		          source,
		          string_length,
		          &error );
#endif
		FSEXT_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		FSEXT_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		result = libbfio_file_range_set(
		          file_io_handle,
		          volume_offset,
		          0,
		          &error );

		FSEXT_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		FSEXT_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		result = libfsext_check_volume_signature_file_io_handle(
		          file_io_handle,
		          &error );

		FSEXT_TEST_ASSERT_NOT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		FSEXT_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	else
	{
		is_in_memory_image = 1;

		fsext_test_volume_build_ext4_image(
		 image_data );

		/* Write synthetic ext4 image to a temporary file to exercise file-path open/close tests
		 */
		temp_file_stream = file_stream_open(
		                    "fsext_test_volume.tmp",
		                    FILE_STREAM_BINARY_OPEN_WRITE );

		FSEXT_TEST_ASSERT_IS_NOT_NULL(
		 "temp_file_stream",
		 temp_file_stream );

		has_temp_file = 1;

		write_count = file_stream_write(
		               temp_file_stream,
		               image_data,
		               FSEXT_TEST_VOLUME_IMAGE_SIZE );

		FSEXT_TEST_ASSERT_EQUAL_SIZE(
		 "write_count",
		 write_count,
		 (size_t) FSEXT_TEST_VOLUME_IMAGE_SIZE );

		result = file_stream_close(
		          temp_file_stream );

		FSEXT_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );

		temp_file_stream = NULL;

		FSEXT_TEST_RUN_WITH_ARGS(
		 "libfsext_volume_open",
		 fsext_test_volume_open,
		 _SYSTEM_STRING( "fsext_test_volume.tmp" ) );

#if defined( HAVE_WIDE_CHARACTER_TYPE )

		FSEXT_TEST_RUN_WITH_ARGS(
		 "libfsext_volume_open_wide",
		 fsext_test_volume_open_wide,
		 _SYSTEM_STRING( "fsext_test_volume.tmp" ) );

#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

		FSEXT_TEST_RUN_WITH_ARGS(
		 "libfsext_volume_open_file_io_handle",
		 fsext_test_volume_open_file_io_handle,
		 _SYSTEM_STRING( "fsext_test_volume.tmp" ) );

		FSEXT_TEST_RUN_WITH_ARGS(
		 "libfsext_volume_open_close",
		 fsext_test_volume_open_close,
		 _SYSTEM_STRING( "fsext_test_volume.tmp" ) );

		remove(
		 "fsext_test_volume.tmp" );

		has_temp_file = 0;

		FSEXT_TEST_RUN_WITH_ARGS(
		 "libfsext_volume_open_file_io_handle",
		 fsext_test_volume_open_file_io_handle_in_memory,
		 image_data,
		 FSEXT_TEST_VOLUME_IMAGE_SIZE );

		FSEXT_TEST_RUN_WITH_ARGS(
		 "libfsext_volume_unopened_getters",
		 fsext_test_volume_unopened_getters,
		 image_data,
		 FSEXT_TEST_VOLUME_IMAGE_SIZE );

#if defined( __GNUC__ ) && !defined( LIBFSEXT_DLL_IMPORT )

		FSEXT_TEST_RUN(
		 "libfsext_internal_volume_read_block_groups",
		 fsext_test_volume_read_block_groups );

#endif /* defined( __GNUC__ ) && !defined( LIBFSEXT_DLL_IMPORT ) */

		result = fsext_test_open_file_io_handle(
		          &file_io_handle,
		          image_data,
		          FSEXT_TEST_VOLUME_IMAGE_SIZE,
		          &error );

		FSEXT_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		FSEXT_TEST_ASSERT_IS_NOT_NULL(
		 "file_io_handle",
		 file_io_handle );

		FSEXT_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	if( ( source != NULL )
	 && ( result != 0 )
	 && ( volume_offset == 0 ) )
	{
		FSEXT_TEST_RUN_WITH_ARGS(
		 "libfsext_volume_open",
		 fsext_test_volume_open,
		 source );

#if defined( HAVE_WIDE_CHARACTER_TYPE )

		FSEXT_TEST_RUN_WITH_ARGS(
		 "libfsext_volume_open_wide",
		 fsext_test_volume_open_wide,
		 source );

#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

		FSEXT_TEST_RUN_WITH_ARGS(
		 "libfsext_volume_open_file_io_handle",
		 fsext_test_volume_open_file_io_handle,
		 source );

		FSEXT_TEST_RUN_WITH_ARGS(
		 "libfsext_volume_open_close",
		 fsext_test_volume_open_close,
		 source );
	}
	if( result != 0 )
	{
		/* Initialize volume for tests
		 */
		result = fsext_test_volume_open_source(
		          &volume,
		          file_io_handle,
		          &error );

		FSEXT_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		FSEXT_TEST_ASSERT_IS_NOT_NULL(
		 "volume",
		 volume );

		FSEXT_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		FSEXT_TEST_RUN_WITH_ARGS(
		 "libfsext_volume_signal_abort",
		 fsext_test_volume_signal_abort,
		 volume );

		FSEXT_TEST_RUN_WITH_ARGS(
		 "libfsext_volume_get_format_version",
		 fsext_test_volume_get_format_version,
		 volume );

		FSEXT_TEST_RUN_WITH_ARGS(
		 "libfsext_volume_get_features_flags",
		 fsext_test_volume_get_features_flags,
		 volume );

		FSEXT_TEST_RUN_WITH_ARGS(
		 "libfsext_volume_get_identifier",
		 fsext_test_volume_get_identifier,
		 volume );

		FSEXT_TEST_RUN_WITH_ARGS(
		 "libfsext_volume_get_utf8_label_size",
		 fsext_test_volume_get_utf8_label_size,
		 volume );

		FSEXT_TEST_RUN_WITH_ARGS(
		 "libfsext_volume_get_utf8_label",
		 fsext_test_volume_get_utf8_label,
		 volume );

		FSEXT_TEST_RUN_WITH_ARGS(
		 "libfsext_volume_get_utf16_label_size",
		 fsext_test_volume_get_utf16_label_size,
		 volume );

		FSEXT_TEST_RUN_WITH_ARGS(
		 "libfsext_volume_get_utf16_label",
		 fsext_test_volume_get_utf16_label,
		 volume );

		FSEXT_TEST_RUN_WITH_ARGS(
		 "libfsext_volume_get_utf8_last_mount_path_size",
		 fsext_test_volume_get_utf8_last_mount_path_size,
		 volume );

		FSEXT_TEST_RUN_WITH_ARGS(
		 "libfsext_volume_get_utf8_last_mount_path",
		 fsext_test_volume_get_utf8_last_mount_path,
		 volume );

		FSEXT_TEST_RUN_WITH_ARGS(
		 "libfsext_volume_get_utf16_last_mount_path_size",
		 fsext_test_volume_get_utf16_last_mount_path_size,
		 volume );

		FSEXT_TEST_RUN_WITH_ARGS(
		 "libfsext_volume_get_utf16_last_mount_path",
		 fsext_test_volume_get_utf16_last_mount_path,
		 volume );

		FSEXT_TEST_RUN_WITH_ARGS(
		 "libfsext_volume_get_last_mount_time",
		 fsext_test_volume_get_last_mount_time,
		 volume );

		FSEXT_TEST_RUN_WITH_ARGS(
		 "libfsext_volume_get_last_written_time",
		 fsext_test_volume_get_last_written_time,
		 volume );

		FSEXT_TEST_RUN_WITH_ARGS(
		 "libfsext_volume_get_root_directory",
		 fsext_test_volume_get_root_directory,
		 volume );

		FSEXT_TEST_RUN_WITH_ARGS(
		 "libfsext_volume_get_number_of_file_entries",
		 fsext_test_volume_get_number_of_file_entries,
		 volume );

		FSEXT_TEST_RUN_WITH_ARGS(
		 "libfsext_volume_get_file_entry_by_inode",
		 fsext_test_volume_get_file_entry_by_inode,
		 volume );

		FSEXT_TEST_RUN_WITH_ARGS(
		 "libfsext_volume_get_file_entry_by_utf8_path",
		 fsext_test_volume_get_file_entry_by_utf8_path,
		 volume,
		 is_in_memory_image );

		FSEXT_TEST_RUN_WITH_ARGS(
		 "libfsext_volume_get_file_entry_by_utf16_path",
		 fsext_test_volume_get_file_entry_by_utf16_path,
		 volume,
		 is_in_memory_image );

		/* Clean up
		 */
		result = fsext_test_volume_close_source(
		          &volume,
		          &error );

		FSEXT_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );

		FSEXT_TEST_ASSERT_IS_NULL(
		 "volume",
		 volume );

		FSEXT_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	if( file_io_handle != NULL )
	{
		if( is_in_memory_image != 0 )
		{
			result = fsext_test_close_file_io_handle(
			          &file_io_handle,
			          &error );

			FSEXT_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 0 );
		}
		else
		{
			result = libbfio_handle_free(
			          &file_io_handle,
			          &error );

			FSEXT_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );
		}
		FSEXT_TEST_ASSERT_IS_NULL(
		 "file_io_handle",
		 file_io_handle );

		FSEXT_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
#endif /* !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 ) */

	return( EXIT_SUCCESS );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( temp_file_stream != NULL )
	{
		file_stream_close(
		 temp_file_stream );
	}
	if( has_temp_file != 0 )
	{
		remove(
		 "fsext_test_volume.tmp" );
	}
	if( volume != NULL )
	{
		libfsext_volume_free(
		 &volume,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	return( EXIT_FAILURE );
}

