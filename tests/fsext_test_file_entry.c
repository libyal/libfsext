/*
 * Library file_entry type test program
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
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "fsext_test_functions.h"
#include "fsext_test_libbfio.h"
#include "fsext_test_libcerror.h"
#include "fsext_test_libfsext.h"
#include "fsext_test_macros.h"
#include "fsext_test_memory.h"
#include "fsext_test_unused.h"

#include "../libfsext/libfsext_definitions.h"
#include "../libfsext/libfsext_file_entry.h"
#include "../libfsext/libfsext_group_descriptor.h"
#include "../libfsext/libfsext_inode.h"
#include "../libfsext/libfsext_inode_table.h"
#include "../libfsext/libfsext_io_handle.h"
#include "../libfsext/libfsext_libcdata.h"
#include "../libfsext/libfsext_superblock.h"
#include "../libfsext/libfsext_volume.h"

#include "../libfsext/fsext_attributes.h"
#include "../libfsext/fsext_directory_entry.h"
#include "../libfsext/fsext_extents.h"
#include "../libfsext/fsext_group_descriptor.h"
#include "../libfsext/fsext_inode.h"
#include "../libfsext/fsext_superblock.h"

#define FSEXT_TEST_FILE_ENTRY_IMAGE_SIZE	16384

/* Helper to write a single extent header + extent into an inode's data_reference
 */
void fsext_test_file_entry_set_single_extent(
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

/* Helper to append a directory entry into a directory block
 */
void fsext_test_file_entry_write_directory_entry(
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

/* Builds a 16 KiB in-memory ext4 image with root dir, regular file, symlinks, device and xattrs
 */
void fsext_test_file_entry_build_ext4_image(
      uint8_t *image_data )
{
	fsext_attributes_entry_t *attr_entry           = NULL;
	fsext_attributes_header_ext4_t *attr_header    = NULL;
	fsext_group_descriptor_ext4_t *group_desc      = NULL;
	fsext_inode_ext4_t *inode                      = NULL;
	fsext_superblock_ext2_t *superblock            = NULL;
	uint8_t *block_data                            = NULL;
	uint8_t *inline_attr_area                      = NULL;
	size_t inode_table_offset                      = 3 * 1024;

	if( memory_set(
	     image_data,
	     0,
	     FSEXT_TEST_FILE_ENTRY_IMAGE_SIZE ) == NULL )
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
	/* EXT4 incompatible features: FILETYPE (0x02) | EXTENTS (0x40)
	 */
	byte_stream_copy_from_uint32_little_endian(
	 superblock->incompatible_features_flags,
	 0x00000042UL );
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

	/* Inode 2 (root directory) at inode_table_offset + 1 * 256
	 */
	inode = (fsext_inode_ext4_t *) &( image_data[ inode_table_offset + ( 1 * 256 ) ] );

	byte_stream_copy_from_uint16_little_endian(
	 inode->file_mode,
	 0x41ed );
	byte_stream_copy_from_uint32_little_endian(
	 inode->data_size_lower,
	 1024 );
	byte_stream_copy_from_uint32_little_endian(
	 inode->access_time,
	 0x554769b4UL );
	byte_stream_copy_from_uint32_little_endian(
	 inode->inode_change_time,
	 0x554769b4UL );
	byte_stream_copy_from_uint32_little_endian(
	 inode->modification_time,
	 0x554769b4UL );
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
	byte_stream_copy_from_uint32_little_endian(
	 inode->creation_time,
	 0x554769b0UL );

	fsext_test_file_entry_set_single_extent(
	 inode->data_reference,
	 7 );

	/* Inode 12 (regular file with extent -> block 8, xattr block -> block 9, and inline xattr)
	 */
	inode = (fsext_inode_ext4_t *) &( image_data[ inode_table_offset + ( 11 * 256 ) ] );

	byte_stream_copy_from_uint16_little_endian(
	 inode->file_mode,
	 0x81a4 );
	byte_stream_copy_from_uint16_little_endian(
	 inode->owner_identifier,
	 1000 );
	byte_stream_copy_from_uint16_little_endian(
	 inode->group_identifier,
	 1000 );
	byte_stream_copy_from_uint32_little_endian(
	 inode->data_size_lower,
	 16 );
	byte_stream_copy_from_uint32_little_endian(
	 inode->access_time,
	 0x554769b4UL );
	byte_stream_copy_from_uint32_little_endian(
	 inode->inode_change_time,
	 0x554769b5UL );
	byte_stream_copy_from_uint32_little_endian(
	 inode->modification_time,
	 0x554769b6UL );
	byte_stream_copy_from_uint32_little_endian(
	 inode->deletion_time,
	 0 );
	byte_stream_copy_from_uint16_little_endian(
	 inode->links_count,
	 1 );
	byte_stream_copy_from_uint32_little_endian(
	 inode->number_of_blocks_lower,
	 2 );
	byte_stream_copy_from_uint32_little_endian(
	 inode->flags,
	 LIBFSEXT_INODE_FLAG_HAS_EXTENTS );
	byte_stream_copy_from_uint32_little_endian(
	 inode->file_acl_block_number_lower,
	 9 );
	byte_stream_copy_from_uint16_little_endian(
	 inode->extended_inode_size,
	 32 );
	byte_stream_copy_from_uint32_little_endian(
	 inode->creation_time,
	 0x554769b0UL );

	fsext_test_file_entry_set_single_extent(
	 inode->data_reference,
	 8 );

	/* Inline xattr inside inode 12 after offset 128 + 32 = 160
	 */
	inline_attr_area = &( image_data[ inode_table_offset + ( 11 * 256 ) + 160 ] );

	byte_stream_copy_from_uint32_little_endian(
	 inline_attr_area,
	 0xea020000UL );

	attr_entry = (fsext_attributes_entry_t *) &( inline_attr_area[ 4 ] );
	attr_entry->name_size  = 4;
	attr_entry->name_index = 1;
	byte_stream_copy_from_uint16_little_endian(
	 attr_entry->value_data_offset,
	 40 );
	byte_stream_copy_from_uint32_little_endian(
	 attr_entry->value_data_size,
	 6 );
	if( memory_copy(
	     &( inline_attr_area[ 4 + 16 ] ),
	     "inl1",
	     4 ) == NULL )
	{
		return;
	}
	if( memory_copy(
	     &( inline_attr_area[ 4 + 40 ] ),
	     "valin1",
	     6 ) == NULL )
	{
		return;
	}

	/* Inode 13 (fast symbolic link: target stored in data_reference)
	 */
	inode = (fsext_inode_ext4_t *) &( image_data[ inode_table_offset + ( 12 * 256 ) ] );

	byte_stream_copy_from_uint16_little_endian(
	 inode->file_mode,
	 0xa1ff );
	byte_stream_copy_from_uint32_little_endian(
	 inode->data_size_lower,
	 5 );
	byte_stream_copy_from_uint16_little_endian(
	 inode->links_count,
	 1 );
	if( memory_copy(
	     inode->data_reference,
	     "file1",
	     5 ) == NULL )
	{
		return;
	}

	/* Inode 14 (character device: major 1, minor 3)
	 */
	inode = (fsext_inode_ext4_t *) &( image_data[ inode_table_offset + ( 13 * 256 ) ] );

	byte_stream_copy_from_uint16_little_endian(
	 inode->file_mode,
	 0x21b6 );
	byte_stream_copy_from_uint16_little_endian(
	 inode->links_count,
	 1 );
	byte_stream_copy_from_uint16_little_endian(
	 inode->data_reference,
	 0x0103 );

	/* Inode 15 is left empty (all zeroes)
	 */

	/* Inode 16 (slow symbolic link: 64-byte target in block 10)
	 */
	inode = (fsext_inode_ext4_t *) &( image_data[ inode_table_offset + ( 15 * 256 ) ] );

	byte_stream_copy_from_uint16_little_endian(
	 inode->file_mode,
	 0xa1ff );
	byte_stream_copy_from_uint32_little_endian(
	 inode->data_size_lower,
	 64 );
	byte_stream_copy_from_uint16_little_endian(
	 inode->links_count,
	 1 );
	byte_stream_copy_from_uint32_little_endian(
	 inode->number_of_blocks_lower,
	 2 );
	byte_stream_copy_from_uint32_little_endian(
	 inode->flags,
	 LIBFSEXT_INODE_FLAG_HAS_EXTENTS );

	fsext_test_file_entry_set_single_extent(
	 inode->data_reference,
	 10 );

	/* Block 7: root directory entries
	 */
	block_data = &( image_data[ 7 * 1024 ] );

	fsext_test_file_entry_write_directory_entry(
	 block_data,
	 0,
	 2,
	 12,
	 ".",
	 1,
	 2 );
	fsext_test_file_entry_write_directory_entry(
	 block_data,
	 12,
	 2,
	 12,
	 "..",
	 2,
	 2 );
	fsext_test_file_entry_write_directory_entry(
	 block_data,
	 24,
	 12,
	 16,
	 "file1",
	 5,
	 1 );
	fsext_test_file_entry_write_directory_entry(
	 block_data,
	 40,
	 13,
	 16,
	 "link1",
	 5,
	 7 );
	fsext_test_file_entry_write_directory_entry(
	 block_data,
	 56,
	 14,
	 16,
	 "dev1",
	 4,
	 3 );
	fsext_test_file_entry_write_directory_entry(
	 block_data,
	 72,
	 15,
	 16,
	 "empty1",
	 6,
	 1 );
	fsext_test_file_entry_write_directory_entry(
	 block_data,
	 88,
	 16,
	 1024 - 88,
	 "link2",
	 5,
	 7 );

	/* Block 8: regular file data
	 */
	if( memory_copy(
	     &( image_data[ 8 * 1024 ] ),
	     "Hello ext4 world",
	     16 ) == NULL )
	{
		return;
	}

	/* Block 9: extended attributes block for inode 12
	 */
	block_data  = &( image_data[ 9 * 1024 ] );
	attr_header = (fsext_attributes_header_ext4_t *) block_data;

	byte_stream_copy_from_uint32_little_endian(
	 attr_header->signature,
	 0xea020000UL );
	byte_stream_copy_from_uint32_little_endian(
	 attr_header->reference_count,
	 1 );
	byte_stream_copy_from_uint32_little_endian(
	 attr_header->number_of_blocks,
	 1 );

	attr_entry = (fsext_attributes_entry_t *) &( block_data[ 32 ] );
	attr_entry->name_size  = 4;
	attr_entry->name_index = 1;
	byte_stream_copy_from_uint16_little_endian(
	 attr_entry->value_data_offset,
	 128 );
	byte_stream_copy_from_uint32_little_endian(
	 attr_entry->value_data_size,
	 8 );
	if( memory_copy(
	     &( block_data[ 32 + 16 ] ),
	     "blk1",
	     4 ) == NULL )
	{
		return;
	}
	if( memory_copy(
	     &( block_data[ 128 ] ),
	     "blockval",
	     8 ) == NULL )
	{
		return;
	}
	/* Block 10: slow symlink target (64 bytes)
	 */
	if( memory_set(
	     &( image_data[ 10 * 1024 ] ),
	     'a',
	     64 ) == NULL )
	{
		return;
	}
}

#if defined( __GNUC__ ) && !defined( LIBFSEXT_DLL_IMPORT )

/* Tests the libfsext_file_entry_initialize function
 * Returns 1 if successful or 0 if not
 */
int fsext_test_file_entry_initialize(
     void )
{
	libcdata_array_t *group_descriptors_array     = NULL;
	libcerror_error_t *error                      = NULL;
	libfsext_file_entry_t *file_entry             = NULL;
	libfsext_group_descriptor_t *group_descriptor = NULL;
	libfsext_inode_t *inode                       = NULL;
	libfsext_inode_table_t *inode_table           = NULL;
	libfsext_io_handle_t *io_handle               = NULL;
	libfsext_superblock_t *superblock             = NULL;
	int entry_index                               = 0;
	int result                                    = 0;

#if defined( HAVE_FSEXT_TEST_MEMORY )
	int number_of_malloc_fail_tests               = 6;
	int number_of_memset_fail_tests               = 1;
	int test_number                               = 0;
#endif

	/* Initialize test
	 */
	result = libfsext_io_handle_initialize(
	          &io_handle,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	io_handle->format_version = 4;
	io_handle->block_size     = 1024;
	io_handle->inode_size     = 128;

	result = libfsext_superblock_initialize(
	          &superblock,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	superblock->block_size                       = 1024;
	superblock->number_of_inodes_per_block_group = 16;

	result = libcdata_array_initialize(
	          &group_descriptors_array,
	          0,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsext_group_descriptor_initialize(
	          &group_descriptor,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	group_descriptor->inode_table_block_number = 1;

	result = libcdata_array_append_entry(
	          group_descriptors_array,
	          &entry_index,
	          (intptr_t *) group_descriptor,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	group_descriptor = NULL;

	result = libfsext_inode_table_initialize(
	          &inode_table,
	          128,
	          io_handle,
	          superblock,
	          group_descriptors_array,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsext_inode_initialize(
	          &inode,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test error cases
	 */
	result = libfsext_file_entry_initialize(
	          NULL,
	          io_handle,
	          NULL,
	          inode_table,
	          2,
	          inode,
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

	result = libfsext_file_entry_initialize(
	          &file_entry,
	          io_handle,
	          NULL,
	          inode_table,
	          2,
	          inode,
	          NULL,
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

	result = libfsext_file_entry_initialize(
	          &file_entry,
	          NULL,
	          NULL,
	          inode_table,
	          2,
	          inode,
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

	result = libfsext_file_entry_initialize(
	          &file_entry,
	          io_handle,
	          NULL,
	          NULL,
	          2,
	          inode,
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

	result = libfsext_file_entry_initialize(
	          &file_entry,
	          io_handle,
	          NULL,
	          inode_table,
	          2,
	          NULL,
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

	/* Test regular case (takes ownership of inode)
	 */
	inode->file_mode = LIBFSEXT_FILE_TYPE_REGULAR_FILE | 0644;
	inode->data_size = 0;

#if defined( HAVE_FSEXT_TEST_MEMORY )
	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		fsext_test_malloc_attempts_before_fail = test_number;

		result = libfsext_file_entry_initialize(
		          &file_entry,
		          io_handle,
		          NULL,
		          inode_table,
		          2,
		          inode,
		          NULL,
		          &error );

		if( fsext_test_malloc_attempts_before_fail != -1 )
		{
			fsext_test_malloc_attempts_before_fail = -1;

			if( file_entry != NULL )
			{
				( (libfsext_internal_file_entry_t *) file_entry )->inode = NULL;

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

			FSEXT_TEST_ASSERT_IS_NULL(
			 "file_entry",
			 file_entry );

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
		fsext_test_memset_attempts_before_fail = test_number;

		result = libfsext_file_entry_initialize(
		          &file_entry,
		          io_handle,
		          NULL,
		          inode_table,
		          2,
		          inode,
		          NULL,
		          &error );

		if( fsext_test_memset_attempts_before_fail != -1 )
		{
			fsext_test_memset_attempts_before_fail = -1;

			if( file_entry != NULL )
			{
				( (libfsext_internal_file_entry_t *) file_entry )->inode = NULL;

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

			FSEXT_TEST_ASSERT_IS_NULL(
			 "file_entry",
			 file_entry );

			FSEXT_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( HAVE_FSEXT_TEST_MEMORY ) */

	result = libfsext_file_entry_initialize(
	          &file_entry,
	          io_handle,
	          NULL,
	          inode_table,
	          2,
	          inode,
	          NULL,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	inode = NULL;

	FSEXT_TEST_ASSERT_IS_NOT_NULL(
	 "file_entry",
	 file_entry );

	FSEXT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test calling internal helpers on valid/invalid inputs
	 */
	result = libfsext_internal_file_entry_get_directory(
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

	result = libfsext_internal_file_entry_get_symbolic_link_data(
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

	result = libfsext_internal_file_entry_get_extended_attributes(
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

	result = libfsext_internal_file_entry_get_sub_file_entry_by_index(
	          NULL,
	          0,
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

	result = libfsext_internal_file_entry_get_sub_file_entry_by_utf8_name(
	          NULL,
	          NULL,
	          0,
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

	result = libfsext_internal_file_entry_get_sub_file_entry_by_utf16_name(
	          NULL,
	          NULL,
	          0,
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

	/* Clean up
	 */
	result = libfsext_file_entry_free(
	          &file_entry,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsext_inode_table_free(
	          &inode_table,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libcdata_array_free(
	          &group_descriptors_array,
	          (int (*)(intptr_t **, libcerror_error_t **)) &libfsext_group_descriptor_free,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsext_superblock_free(
	          &superblock,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsext_io_handle_free(
	          &io_handle,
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
	if( inode != NULL )
	{
		libfsext_inode_free(
		 &inode,
		 NULL );
	}
	if( inode_table != NULL )
	{
		libfsext_inode_table_free(
		 &inode_table,
		 NULL );
	}
	if( group_descriptor != NULL )
	{
		libfsext_group_descriptor_free(
		 &group_descriptor,
		 NULL );
	}
	if( group_descriptors_array != NULL )
	{
		libcdata_array_free(
		 &group_descriptors_array,
		 (int (*)(intptr_t **, libcerror_error_t **)) &libfsext_group_descriptor_free,
		 NULL );
	}
	if( superblock != NULL )
	{
		libfsext_superblock_free(
		 &superblock,
		 NULL );
	}
	if( io_handle != NULL )
	{
		libfsext_io_handle_free(
		 &io_handle,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( __GNUC__ ) && !defined( LIBFSEXT_DLL_IMPORT ) */

/* Tests the libfsext_file_entry_free function
 * Returns 1 if successful or 0 if not
 */
int fsext_test_file_entry_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libfsext_file_entry_free(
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

/* Tests all file entry getters, directory traversal, symlinks, devices, xattrs and I/O
 * Returns 1 if successful or 0 if not
 */
int fsext_test_file_entry_operations(
     void )
{
	uint8_t image_data[ FSEXT_TEST_FILE_ENTRY_IMAGE_SIZE ];
	uint8_t buffer[ 64 ];
	uint8_t utf8_string[ 128 ];
	uint16_t utf16_string[ 128 ];
	uint16_t utf16_file1_name[ 5 ]                  = { 'f', 'i', 'l', 'e', '1' };
	uint16_t utf16_missing_name[ 4 ]                = { 'n', 'o', 'p', 'e' };
	uint16_t utf16_xattr_name[ 9 ]                  = { 'u', 's', 'e', 'r', '.', 'b', 'l', 'k', '1' };

	libbfio_handle_t *file_io_handle                = NULL;
	libcerror_error_t *error                        = NULL;
	libfsext_extended_attribute_t *extended_attr    = NULL;
	libfsext_file_entry_t *dev_entry                = NULL;
	libfsext_file_entry_t *empty_entry              = NULL;
	libfsext_file_entry_t *file_entry               = NULL;
	libfsext_file_entry_t *link1_entry              = NULL;
	libfsext_file_entry_t *link2_entry              = NULL;
	libfsext_file_entry_t *root_entry               = NULL;
	libfsext_file_entry_t *sub_entry                = NULL;
	libfsext_volume_t *volume                       = NULL;
	size64_t extent_size                            = 0;
	size64_t size                                   = 0;
	off64_t extent_offset                           = 0;
	off64_t offset                                  = 0;
	ssize_t read_count                              = 0;
	size_t string_size                              = 0;
	int64_t posix_time                              = 0;
	uint32_t device_identifier                      = 0;
	uint32_t extent_flags                           = 0;
	uint32_t group_identifier                       = 0;
	uint32_t inode_number                           = 0;
	uint32_t owner_identifier                       = 0;
	int32_t deletion_time                           = 0;
	uint16_t file_mode                              = 0;
	uint16_t number_of_links                        = 0;
	uint8_t major_device_number                     = 0;
	uint8_t minor_device_number                     = 0;
	int number_of_extended_attributes               = 0;
	int number_of_extents                           = 0;
	int number_of_sub_entries                       = 0;
	int result                                      = 0;

#if defined( HAVE_FSEXT_TEST_MEMORY )
	int test_number                                 = 0;
#endif

	/* Build and open in-memory ext4 image
	 */
	fsext_test_file_entry_build_ext4_image(
	 image_data );

	result = fsext_test_open_file_io_handle(
	          &file_io_handle,
	          image_data,
	          FSEXT_TEST_FILE_ENTRY_IMAGE_SIZE,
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

	/* Retrieve root directory
	 */
	result = libfsext_volume_get_root_directory(
	          volume,
	          &root_entry,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSEXT_TEST_ASSERT_IS_NOT_NULL(
	 "root_entry",
	 root_entry );

	/* Test root directory sub file entries
	 */
	result = libfsext_file_entry_get_number_of_sub_file_entries(
	          root_entry,
	          &number_of_sub_entries,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "number_of_sub_entries",
	 number_of_sub_entries,
	 5 );

	result = libfsext_file_entry_get_number_of_sub_file_entries(
	          NULL,
	          &number_of_sub_entries,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsext_file_entry_get_sub_file_entry_by_index(
	          root_entry,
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

	result = libfsext_file_entry_get_sub_file_entry_by_index(
	          NULL,
	          0,
	          &sub_entry,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsext_file_entry_get_sub_file_entry_by_index(
	          root_entry,
	          99,
	          &sub_entry,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test sub_file_entry lookup by UTF-8 and UTF-16 name
	 */
	result = libfsext_file_entry_get_sub_file_entry_by_utf8_name(
	          root_entry,
	          (const uint8_t *) "link1",
	          5,
	          &link1_entry,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsext_file_entry_get_sub_file_entry_by_utf8_name(
	          root_entry,
	          (const uint8_t *) "dev1",
	          4,
	          &dev_entry,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsext_file_entry_get_sub_file_entry_by_utf8_name(
	          root_entry,
	          (const uint8_t *) "empty1",
	          6,
	          &empty_entry,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsext_file_entry_get_sub_file_entry_by_utf8_name(
	          root_entry,
	          (const uint8_t *) "link2",
	          5,
	          &link2_entry,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsext_file_entry_get_sub_file_entry_by_utf8_name(
	          root_entry,
	          (const uint8_t *) "nope",
	          4,
	          &sub_entry,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libfsext_file_entry_get_sub_file_entry_by_utf8_name(
	          NULL,
	          (const uint8_t *) "file1",
	          5,
	          &sub_entry,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsext_file_entry_get_sub_file_entry_by_utf16_name(
	          root_entry,
	          utf16_file1_name,
	          5,
	          &sub_entry,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsext_file_entry_free(
	          &sub_entry,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsext_file_entry_get_sub_file_entry_by_utf16_name(
	          root_entry,
	          utf16_missing_name,
	          4,
	          &sub_entry,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libfsext_file_entry_get_sub_file_entry_by_utf16_name(
	          NULL,
	          utf16_file1_name,
	          5,
	          &sub_entry,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test is_empty on regular file and empty inode
	 */
	result = libfsext_file_entry_is_empty(
	          file_entry,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libfsext_file_entry_is_empty(
	          empty_entry,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsext_file_entry_is_empty(
	          NULL,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test metadata getters on regular file (inode 12)
	 */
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

	result = libfsext_file_entry_get_inode_number(
	          NULL,
	          &inode_number,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsext_file_entry_get_inode_number(
	          file_entry,
	          NULL,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsext_file_entry_get_access_time(
	          file_entry,
	          &posix_time,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsext_file_entry_get_access_time(
	          NULL,
	          &posix_time,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsext_file_entry_get_creation_time(
	          file_entry,
	          &posix_time,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsext_file_entry_get_creation_time(
	          NULL,
	          &posix_time,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsext_file_entry_get_inode_change_time(
	          file_entry,
	          &posix_time,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsext_file_entry_get_inode_change_time(
	          NULL,
	          &posix_time,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsext_file_entry_get_modification_time(
	          file_entry,
	          &posix_time,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsext_file_entry_get_modification_time(
	          NULL,
	          &posix_time,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsext_file_entry_get_deletion_time(
	          file_entry,
	          &deletion_time,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsext_file_entry_get_deletion_time(
	          NULL,
	          &deletion_time,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsext_file_entry_get_file_mode(
	          file_entry,
	          &file_mode,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSEXT_TEST_ASSERT_EQUAL_UINT16(
	 "file_mode",
	 file_mode,
	 (uint16_t) 0x81a4 );

	result = libfsext_file_entry_get_file_mode(
	          NULL,
	          &file_mode,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsext_file_entry_get_number_of_links(
	          file_entry,
	          &number_of_links,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSEXT_TEST_ASSERT_EQUAL_UINT16(
	 "number_of_links",
	 number_of_links,
	 (uint16_t) 1 );

	result = libfsext_file_entry_get_number_of_links(
	          NULL,
	          &number_of_links,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsext_file_entry_get_owner_identifier(
	          file_entry,
	          &owner_identifier,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSEXT_TEST_ASSERT_EQUAL_UINT32(
	 "owner_identifier",
	 owner_identifier,
	 (uint32_t) 1000 );

	result = libfsext_file_entry_get_owner_identifier(
	          NULL,
	          &owner_identifier,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsext_file_entry_get_group_identifier(
	          file_entry,
	          &group_identifier,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSEXT_TEST_ASSERT_EQUAL_UINT32(
	 "group_identifier",
	 group_identifier,
	 (uint32_t) 1000 );

	result = libfsext_file_entry_get_group_identifier(
	          NULL,
	          &group_identifier,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test device getters on dev1 and regular file
	 */
	result = libfsext_file_entry_get_device_identifier(
	          dev_entry,
	          &device_identifier,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsext_file_entry_get_device_identifier(
	          NULL,
	          &device_identifier,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsext_file_entry_get_device_number(
	          dev_entry,
	          &major_device_number,
	          &minor_device_number,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSEXT_TEST_ASSERT_EQUAL_UINT8(
	 "major_device_number",
	 major_device_number,
	 (uint8_t) 1 );

	FSEXT_TEST_ASSERT_EQUAL_UINT8(
	 "minor_device_number",
	 minor_device_number,
	 (uint8_t) 3 );

	result = libfsext_file_entry_get_device_number(
	          NULL,
	          &major_device_number,
	          &minor_device_number,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test UTF-8 and UTF-16 name getters (including root without directory_entry)
	 */
	result = libfsext_file_entry_get_utf8_name_size(
	          root_entry,
	          &string_size,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libfsext_file_entry_get_utf8_name_size(
	          file_entry,
	          &string_size,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSEXT_TEST_ASSERT_EQUAL_SIZE(
	 "string_size",
	 string_size,
	 (size_t) 6 );

	result = libfsext_file_entry_get_utf8_name(
	          file_entry,
	          utf8_string,
	          128,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsext_file_entry_get_utf8_name(
	          root_entry,
	          utf8_string,
	          128,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libfsext_file_entry_get_utf8_name_size(
	          NULL,
	          &string_size,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsext_file_entry_get_utf8_name(
	          NULL,
	          utf8_string,
	          128,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsext_file_entry_get_utf16_name_size(
	          root_entry,
	          &string_size,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libfsext_file_entry_get_utf16_name_size(
	          file_entry,
	          &string_size,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsext_file_entry_get_utf16_name(
	          file_entry,
	          utf16_string,
	          128,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsext_file_entry_get_utf16_name(
	          root_entry,
	          utf16_string,
	          128,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libfsext_file_entry_get_utf16_name_size(
	          NULL,
	          &string_size,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsext_file_entry_get_utf16_name(
	          NULL,
	          utf16_string,
	          128,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test fast symlink (link1), slow symlink (link2), and non-symlink (file1)
	 */
	result = libfsext_file_entry_get_utf8_symbolic_link_target_size(
	          file_entry,
	          &string_size,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libfsext_file_entry_get_utf8_symbolic_link_target_size(
	          link1_entry,
	          &string_size,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSEXT_TEST_ASSERT_EQUAL_SIZE(
	 "string_size",
	 string_size,
	 (size_t) 6 );

	result = libfsext_file_entry_get_utf8_symbolic_link_target(
	          link1_entry,
	          utf8_string,
	          128,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsext_file_entry_get_utf16_symbolic_link_target_size(
	          link1_entry,
	          &string_size,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsext_file_entry_get_utf16_symbolic_link_target(
	          link1_entry,
	          utf16_string,
	          128,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsext_file_entry_get_utf8_symbolic_link_target_size(
	          link2_entry,
	          &string_size,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSEXT_TEST_ASSERT_EQUAL_SIZE(
	 "string_size",
	 string_size,
	 (size_t) 65 );

	result = libfsext_file_entry_get_utf8_symbolic_link_target(
	          link2_entry,
	          utf8_string,
	          128,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsext_file_entry_get_utf8_symbolic_link_target(
	          file_entry,
	          utf8_string,
	          128,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libfsext_file_entry_get_utf16_symbolic_link_target_size(
	          file_entry,
	          &string_size,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libfsext_file_entry_get_utf16_symbolic_link_target(
	          file_entry,
	          utf16_string,
	          128,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libfsext_file_entry_get_utf8_symbolic_link_target_size(
	          NULL,
	          &string_size,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsext_file_entry_get_utf8_symbolic_link_target(
	          NULL,
	          utf8_string,
	          128,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsext_file_entry_get_utf16_symbolic_link_target_size(
	          NULL,
	          &string_size,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsext_file_entry_get_utf16_symbolic_link_target(
	          NULL,
	          utf16_string,
	          128,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test extended attributes on file1 (inline + block)
	 */
	result = libfsext_file_entry_get_number_of_extended_attributes(
	          file_entry,
	          &number_of_extended_attributes,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "number_of_extended_attributes",
	 number_of_extended_attributes,
	 2 );

	result = libfsext_file_entry_get_number_of_extended_attributes(
	          NULL,
	          &number_of_extended_attributes,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsext_file_entry_get_extended_attribute_by_index(
	          file_entry,
	          0,
	          &extended_attr,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsext_extended_attribute_free(
	          &extended_attr,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsext_file_entry_get_extended_attribute_by_index(
	          NULL,
	          0,
	          &extended_attr,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsext_file_entry_has_extended_attribute_by_utf8_name(
	          file_entry,
	          (const uint8_t *) "user.inl1",
	          9,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsext_file_entry_has_extended_attribute_by_utf8_name(
	          file_entry,
	          (const uint8_t *) "user.none",
	          9,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libfsext_file_entry_has_extended_attribute_by_utf8_name(
	          NULL,
	          (const uint8_t *) "user.inl1",
	          9,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsext_file_entry_has_extended_attribute_by_utf16_name(
	          file_entry,
	          utf16_xattr_name,
	          9,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsext_file_entry_has_extended_attribute_by_utf16_name(
	          file_entry,
	          utf16_missing_name,
	          4,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libfsext_file_entry_has_extended_attribute_by_utf16_name(
	          NULL,
	          utf16_xattr_name,
	          9,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsext_file_entry_get_extended_attribute_by_utf8_name(
	          file_entry,
	          (const uint8_t *) "user.inl1",
	          9,
	          &extended_attr,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsext_extended_attribute_free(
	          &extended_attr,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsext_file_entry_get_extended_attribute_by_utf8_name(
	          file_entry,
	          (const uint8_t *) "user.none",
	          9,
	          &extended_attr,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libfsext_file_entry_get_extended_attribute_by_utf8_name(
	          NULL,
	          (const uint8_t *) "user.inl1",
	          9,
	          &extended_attr,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsext_file_entry_get_extended_attribute_by_utf16_name(
	          file_entry,
	          utf16_xattr_name,
	          9,
	          &extended_attr,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsext_extended_attribute_free(
	          &extended_attr,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsext_file_entry_get_extended_attribute_by_utf16_name(
	          file_entry,
	          utf16_missing_name,
	          4,
	          &extended_attr,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libfsext_file_entry_get_extended_attribute_by_utf16_name(
	          NULL,
	          utf16_xattr_name,
	          9,
	          &extended_attr,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test data stream operations on file1
	 */
	result = libfsext_file_entry_get_size(
	          file_entry,
	          &size,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSEXT_TEST_ASSERT_EQUAL_UINT64(
	 "size",
	 size,
	 (size64_t) 16 );

	result = libfsext_file_entry_get_size(
	          NULL,
	          &size,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsext_file_entry_get_size(
	          file_entry,
	          NULL,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsext_file_entry_get_offset(
	          file_entry,
	          &offset,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSEXT_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) 0 );

	result = libfsext_file_entry_get_offset(
	          NULL,
	          &offset,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	read_count = libfsext_file_entry_read_buffer(
	              file_entry,
	              buffer,
	              16,
	              &error );

	FSEXT_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 16 );

	result = memory_compare(
	          buffer,
	          "Hello ext4 world",
	          16 );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	read_count = libfsext_file_entry_read_buffer(
	              NULL,
	              buffer,
	              16,
	              &error );

	FSEXT_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	libcerror_error_free(
	 &error );

	read_count = libfsext_file_entry_read_buffer_at_offset(
	              file_entry,
	              buffer,
	              5,
	              6,
	              &error );

	FSEXT_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 5 );

	result = memory_compare(
	          buffer,
	          "ext4 ",
	          5 );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	read_count = libfsext_file_entry_read_buffer_at_offset(
	              NULL,
	              buffer,
	              5,
	              0,
	              &error );

	FSEXT_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	libcerror_error_free(
	 &error );

	offset = libfsext_file_entry_seek_offset(
	          file_entry,
	          0,
	          SEEK_SET,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) 0 );

	offset = libfsext_file_entry_seek_offset(
	          NULL,
	          0,
	          SEEK_SET,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) -1 );

	libcerror_error_free(
	 &error );

	/* Test extents on file1
	 */
	result = libfsext_file_entry_get_number_of_extents(
	          file_entry,
	          &number_of_extents,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "number_of_extents",
	 number_of_extents,
	 1 );

	result = libfsext_file_entry_get_number_of_extents(
	          NULL,
	          &number_of_extents,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsext_file_entry_get_extent_by_index(
	          file_entry,
	          0,
	          &extent_offset,
	          &extent_size,
	          &extent_flags,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSEXT_TEST_ASSERT_EQUAL_INT64(
	 "extent_offset",
	 extent_offset,
	 (int64_t) ( 8 * 1024 ) );

	result = libfsext_file_entry_get_extent_by_index(
	          NULL,
	          0,
	          &extent_offset,
	          &extent_size,
	          &extent_flags,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test additional error cases on file_entry, root_entry, empty_entry, link1_entry
	 */
	result = libfsext_file_entry_get_offset(
	          file_entry,
	          NULL,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsext_file_entry_get_offset(
	          root_entry,
	          &offset,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	read_count = libfsext_file_entry_read_buffer(
	              root_entry,
	              buffer,
	              16,
	              &error );

	FSEXT_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	libcerror_error_free(
	 &error );

	read_count = libfsext_file_entry_read_buffer_at_offset(
	              root_entry,
	              buffer,
	              16,
	              0,
	              &error );

	FSEXT_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	libcerror_error_free(
	 &error );

	offset = libfsext_file_entry_seek_offset(
	          root_entry,
	          0,
	          SEEK_SET,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) -1 );

	libcerror_error_free(
	 &error );

	offset = libfsext_file_entry_seek_offset(
	          file_entry,
	          -1,
	          SEEK_SET,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) -1 );

	libcerror_error_free(
	 &error );

	result = libfsext_file_entry_get_number_of_extents(
	          file_entry,
	          NULL,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsext_file_entry_get_number_of_extents(
	          empty_entry,
	          &number_of_extents,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "number_of_extents",
	 number_of_extents,
	 0 );

	result = libfsext_file_entry_get_extent_by_index(
	          file_entry,
	          -1,
	          &extent_offset,
	          &extent_size,
	          &extent_flags,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsext_file_entry_get_extent_by_index(
	          empty_entry,
	          0,
	          &extent_offset,
	          &extent_size,
	          &extent_flags,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsext_file_entry_get_number_of_sub_file_entries(
	          file_entry,
	          &number_of_sub_entries,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "number_of_sub_entries",
	 number_of_sub_entries,
	 0 );

	result = libfsext_file_entry_get_sub_file_entry_by_index(
	          file_entry,
	          0,
	          &sub_entry,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsext_file_entry_get_sub_file_entry_by_index(
	          root_entry,
	          -1,
	          &sub_entry,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsext_file_entry_get_sub_file_entry_by_index(
	          root_entry,
	          0,
	          NULL,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	sub_entry = (libfsext_file_entry_t *) 0x12345678UL;

	result = libfsext_file_entry_get_sub_file_entry_by_index(
	          root_entry,
	          0,
	          &sub_entry,
	          &error );

	sub_entry = NULL;

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsext_file_entry_get_sub_file_entry_by_utf8_name(
	          file_entry,
	          (const uint8_t *) "file1",
	          5,
	          &sub_entry,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsext_file_entry_get_sub_file_entry_by_utf8_name(
	          root_entry,
	          NULL,
	          5,
	          &sub_entry,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsext_file_entry_get_sub_file_entry_by_utf8_name(
	          root_entry,
	          (const uint8_t *) "file1",
	          5,
	          NULL,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsext_file_entry_get_sub_file_entry_by_utf16_name(
	          file_entry,
	          utf16_file1_name,
	          5,
	          &sub_entry,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsext_file_entry_get_sub_file_entry_by_utf16_name(
	          root_entry,
	          NULL,
	          5,
	          &sub_entry,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsext_file_entry_get_sub_file_entry_by_utf16_name(
	          root_entry,
	          utf16_file1_name,
	          5,
	          NULL,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsext_file_entry_get_extended_attribute_by_index(
	          file_entry,
	          -1,
	          &extended_attr,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsext_file_entry_get_extended_attribute_by_index(
	          file_entry,
	          0,
	          NULL,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsext_file_entry_get_extended_attribute_by_utf8_name(
	          file_entry,
	          NULL,
	          9,
	          &extended_attr,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsext_file_entry_get_extended_attribute_by_utf8_name(
	          file_entry,
	          (const uint8_t *) "user.inl1",
	          9,
	          NULL,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsext_file_entry_get_extended_attribute_by_utf16_name(
	          file_entry,
	          NULL,
	          9,
	          &extended_attr,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsext_file_entry_get_extended_attribute_by_utf16_name(
	          file_entry,
	          utf16_xattr_name,
	          9,
	          NULL,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsext_file_entry_get_number_of_extended_attributes(
	          dev_entry,
	          &number_of_extended_attributes,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "number_of_extended_attributes",
	 number_of_extended_attributes,
	 0 );

#if defined( HAVE_FSEXT_TEST_MEMORY )
	/* Test malloc failures on sub-entry, symlink, and extended-attribute lookups
	 */
	for( test_number = 0;
	     test_number < 4;
	     test_number++ )
	{
		fsext_test_malloc_attempts_before_fail = test_number;

		result = libfsext_file_entry_get_sub_file_entry_by_index(
		          root_entry,
		          0,
		          &sub_entry,
		          &error );

		if( fsext_test_malloc_attempts_before_fail != -1 )
		{
			fsext_test_malloc_attempts_before_fail = -1;

			if( sub_entry != NULL )
			{
				libfsext_file_entry_free(
				 &sub_entry,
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
	for( test_number = 0;
	     test_number < 4;
	     test_number++ )
	{
		fsext_test_malloc_attempts_before_fail = test_number;

		result = libfsext_file_entry_get_sub_file_entry_by_utf8_name(
		          root_entry,
		          (const uint8_t *) "file1",
		          5,
		          &sub_entry,
		          &error );

		if( fsext_test_malloc_attempts_before_fail != -1 )
		{
			fsext_test_malloc_attempts_before_fail = -1;

			if( sub_entry != NULL )
			{
				libfsext_file_entry_free(
				 &sub_entry,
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
	for( test_number = 0;
	     test_number < 4;
	     test_number++ )
	{
		fsext_test_malloc_attempts_before_fail = test_number;

		result = libfsext_file_entry_get_sub_file_entry_by_utf16_name(
		          root_entry,
		          utf16_file1_name,
		          5,
		          &sub_entry,
		          &error );

		if( fsext_test_malloc_attempts_before_fail != -1 )
		{
			fsext_test_malloc_attempts_before_fail = -1;

			if( sub_entry != NULL )
			{
				libfsext_file_entry_free(
				 &sub_entry,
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
	for( test_number = 0;
	     test_number < 4;
	     test_number++ )
	{
		fsext_test_malloc_attempts_before_fail = test_number;

		result = libfsext_file_entry_get_extended_attribute_by_index(
		          file_entry,
		          0,
		          &extended_attr,
		          &error );

		if( fsext_test_malloc_attempts_before_fail != -1 )
		{
			fsext_test_malloc_attempts_before_fail = -1;

			if( extended_attr != NULL )
			{
				libfsext_extended_attribute_free(
				 &extended_attr,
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
	for( test_number = 0;
	     test_number < 4;
	     test_number++ )
	{
		fsext_test_malloc_attempts_before_fail = test_number;

		result = libfsext_file_entry_get_extended_attribute_by_utf8_name(
		          file_entry,
		          (const uint8_t *) "user.inl1",
		          9,
		          &extended_attr,
		          &error );

		if( fsext_test_malloc_attempts_before_fail != -1 )
		{
			fsext_test_malloc_attempts_before_fail = -1;

			if( extended_attr != NULL )
			{
				libfsext_extended_attribute_free(
				 &extended_attr,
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
	for( test_number = 0;
	     test_number < 4;
	     test_number++ )
	{
		fsext_test_malloc_attempts_before_fail = test_number;

		result = libfsext_file_entry_get_extended_attribute_by_utf16_name(
		          file_entry,
		          utf16_xattr_name,
		          9,
		          &extended_attr,
		          &error );

		if( fsext_test_malloc_attempts_before_fail != -1 )
		{
			fsext_test_malloc_attempts_before_fail = -1;

			if( extended_attr != NULL )
			{
				libfsext_extended_attribute_free(
				 &extended_attr,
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

	/* Clean up
	 */
	result = libfsext_file_entry_free(
	          &link2_entry,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsext_file_entry_free(
	          &empty_entry,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsext_file_entry_free(
	          &dev_entry,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsext_file_entry_free(
	          &link1_entry,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsext_file_entry_free(
	          &file_entry,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsext_file_entry_free(
	          &root_entry,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsext_volume_close(
	          volume,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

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
	if( extended_attr != NULL )
	{
		libfsext_extended_attribute_free(
		 &extended_attr,
		 NULL );
	}
	if( sub_entry != NULL )
	{
		libfsext_file_entry_free(
		 &sub_entry,
		 NULL );
	}
	if( link2_entry != NULL )
	{
		libfsext_file_entry_free(
		 &link2_entry,
		 NULL );
	}
	if( empty_entry != NULL )
	{
		libfsext_file_entry_free(
		 &empty_entry,
		 NULL );
	}
	if( dev_entry != NULL )
	{
		libfsext_file_entry_free(
		 &dev_entry,
		 NULL );
	}
	if( link1_entry != NULL )
	{
		libfsext_file_entry_free(
		 &link1_entry,
		 NULL );
	}
	if( file_entry != NULL )
	{
		libfsext_file_entry_free(
		 &file_entry,
		 NULL );
	}
	if( root_entry != NULL )
	{
		libfsext_file_entry_free(
		 &root_entry,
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

/* Tests file entry lazy-load memory failures and getter error cases
 * Returns 1 if successful or 0 if not
 */
int fsext_test_file_entry_error_cases(
     void )
{
	uint8_t image_data[ FSEXT_TEST_FILE_ENTRY_IMAGE_SIZE ];
	uint8_t utf8_string[ 128 ];
	uint16_t utf16_string[ 128 ];

	libbfio_handle_t *file_io_handle = NULL;
	libcerror_error_t *error         = NULL;
	libfsext_file_entry_t *entry     = NULL;
	libfsext_volume_t *volume        = NULL;
	size_t string_size               = 0;
	int result                       = 0;

#if defined( HAVE_FSEXT_TEST_MEMORY )
	int number_of_entries            = 0;
	int test_number                  = 0;
#endif

	fsext_test_file_entry_build_ext4_image(
	 image_data );

	result = fsext_test_open_file_io_handle(
	          &file_io_handle,
	          image_data,
	          FSEXT_TEST_FILE_ENTRY_IMAGE_SIZE,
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

	/* Test fresh root directory lazy-load failure paths
	 */
#if defined( HAVE_FSEXT_TEST_MEMORY )
	for( test_number = 0;
	     test_number < 6;
	     test_number++ )
	{
		result = libfsext_volume_get_root_directory(
		          volume,
		          &entry,
		          &error );

		FSEXT_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		fsext_test_malloc_attempts_before_fail = test_number;

		result = libfsext_file_entry_get_number_of_sub_file_entries(
		          entry,
		          &number_of_entries,
		          &error );

		if( fsext_test_malloc_attempts_before_fail != -1 )
		{
			fsext_test_malloc_attempts_before_fail = -1;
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
		result = libfsext_file_entry_free(
		          &entry,
		          &error );

		FSEXT_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );
	}
	/* Test fresh symlink lazy-load failure paths (inline and block-backed)
	 */
	for( test_number = 0;
	     test_number < 3;
	     test_number++ )
	{
		result = libfsext_volume_get_file_entry_by_inode(
		          volume,
		          13,
		          &entry,
		          &error );

		FSEXT_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		fsext_test_malloc_attempts_before_fail = test_number;

		result = libfsext_file_entry_get_utf8_symbolic_link_target_size(
		          entry,
		          &string_size,
		          &error );

		if( fsext_test_malloc_attempts_before_fail != -1 )
		{
			fsext_test_malloc_attempts_before_fail = -1;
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
		result = libfsext_file_entry_free(
		          &entry,
		          &error );

		FSEXT_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );
	}
	/* Test fresh file xattr lazy-load failure paths
	 */
	for( test_number = 0;
	     test_number < 6;
	     test_number++ )
	{
		result = libfsext_volume_get_file_entry_by_inode(
		          volume,
		          12,
		          &entry,
		          &error );

		FSEXT_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		fsext_test_malloc_attempts_before_fail = test_number;

		result = libfsext_file_entry_get_number_of_extended_attributes(
		          entry,
		          &number_of_entries,
		          &error );

		if( fsext_test_malloc_attempts_before_fail != -1 )
		{
			fsext_test_malloc_attempts_before_fail = -1;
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
		result = libfsext_file_entry_free(
		          &entry,
		          &error );

		FSEXT_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );
	}
#endif /* defined( HAVE_FSEXT_TEST_MEMORY ) */

	/* Test symlink getters on regular file (non-symlink) and invalid output args
	 */
	result = libfsext_volume_get_file_entry_by_inode(
	          volume,
	          12,
	          &entry,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsext_file_entry_get_utf8_symbolic_link_target_size(
	          entry,
	          &string_size,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libfsext_file_entry_get_utf8_symbolic_link_target(
	          entry,
	          utf8_string,
	          128,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libfsext_file_entry_get_utf16_symbolic_link_target_size(
	          entry,
	          &string_size,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libfsext_file_entry_get_utf16_symbolic_link_target(
	          entry,
	          utf16_string,
	          128,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libfsext_file_entry_get_utf8_name_size(
	          entry,
	          &string_size,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libfsext_file_entry_get_utf8_name(
	          entry,
	          utf8_string,
	          128,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libfsext_file_entry_get_utf16_name_size(
	          entry,
	          &string_size,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libfsext_file_entry_get_utf16_name(
	          entry,
	          utf16_string,
	          128,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libfsext_file_entry_free(
	          &entry,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsext_volume_close(
	          volume,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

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
	if( entry != NULL )
	{
		libfsext_file_entry_free(
		 &entry,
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
     int argc FSEXT_TEST_ATTRIBUTE_UNUSED,
     wchar_t * const argv[] FSEXT_TEST_ATTRIBUTE_UNUSED )
#else
int main(
     int argc FSEXT_TEST_ATTRIBUTE_UNUSED,
     char * const argv[] FSEXT_TEST_ATTRIBUTE_UNUSED )
#endif
{
	FSEXT_TEST_UNREFERENCED_PARAMETER( argc )
	FSEXT_TEST_UNREFERENCED_PARAMETER( argv )

#if defined( __GNUC__ ) && !defined( LIBFSEXT_DLL_IMPORT )

	FSEXT_TEST_RUN(
	 "libfsext_file_entry_initialize",
	 fsext_test_file_entry_initialize );

#endif

	FSEXT_TEST_RUN(
	 "libfsext_file_entry_free",
	 fsext_test_file_entry_free );

	FSEXT_TEST_RUN(
	 "libfsext_file_entry_operations",
	 fsext_test_file_entry_operations );

	FSEXT_TEST_RUN(
	 "libfsext_file_entry_error_cases",
	 fsext_test_file_entry_error_cases );

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
