/*
 * Synthetic ext4 test image generator for tools tests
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

#include "fsext_test_libfsext.h"
#include "fsext_test_tools_image.h"

#include "../libfsext/fsext_attributes.h"
#include "../libfsext/fsext_directory_entry.h"
#include "../libfsext/fsext_extents.h"
#include "../libfsext/fsext_group_descriptor.h"
#include "../libfsext/fsext_inode.h"
#include "../libfsext/fsext_superblock.h"
#include "../libfsext/libfsext_definitions.h"

/* Helper to write a directory entry into a block
 * Returns 1 if successful or -1 on error
 */
static int fsext_test_tools_write_directory_entry(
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
		return( -1 );
	}
	return( 1 );
}

/* Helper to write a single extent into an inode's data_reference
 */
static void fsext_test_tools_write_single_extent(
             fsext_inode_ext4_t *inode,
             uint32_t physical_block )
{
	fsext_extent_ext4_t *extent         = NULL;
	fsext_extents_header_ext4_t *header = NULL;

	header = (fsext_extents_header_ext4_t *) inode->data_reference;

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

	extent = (fsext_extent_ext4_t *) &( inode->data_reference[ 12 ] );

	byte_stream_copy_from_uint32_little_endian(
	 extent->logical_block_number,
	 0 );
	byte_stream_copy_from_uint16_little_endian(
	 extent->number_of_blocks,
	 1 );
	byte_stream_copy_from_uint32_little_endian(
	 extent->physical_block_number_lower,
	 physical_block );
}

/* Generates a 16 KiB synthetic ext4 image in newly allocated memory
 * Returns a pointer to the image data if successful or NULL on error
 */
uint8_t *fsext_test_tools_generate_ext4_image(
          void )
{
	uint8_t uuid_data[ 16 ] = {
		0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08,
		0x09, 0x0a, 0x0b, 0x0c, 0x0d, 0x0e, 0x0f, 0x10 };

	fsext_attributes_entry_t *attr_entry        = NULL;
	fsext_attributes_header_ext4_t *attr_header = NULL;
	fsext_group_descriptor_ext4_t *group_desc   = NULL;
	fsext_inode_ext4_t *inode                   = NULL;
	fsext_superblock_ext2_t *superblock         = NULL;
	uint8_t *block_data                         = NULL;
	uint8_t *image_data                         = NULL;
	uint8_t *inline_attr_area                   = NULL;
	size_t inode_table_offset                   = 3 * 1024;

	image_data = (uint8_t *) memory_allocate(
	                          FSEXT_TEST_TOOLS_IMAGE_SIZE );

	if( image_data == NULL )
	{
		return( NULL );
	}
	if( memory_set(
	     image_data,
	     0,
	     FSEXT_TEST_TOOLS_IMAGE_SIZE ) == NULL )
	{
		goto on_error;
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
	 1700000000 );
	byte_stream_copy_from_uint32_little_endian(
	 superblock->last_written_time,
	 1700000100 );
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
	 superblock->compatible_features_flags,
	 0x00000008UL );
	byte_stream_copy_from_uint32_little_endian(
	 superblock->incompatible_features_flags,
	 0x00000002UL | 0x00000040UL );
	byte_stream_copy_from_uint32_little_endian(
	 superblock->read_only_compatible_features_flags,
	 0x00000040UL );

	if( memory_copy(
	     superblock->file_system_identifier,
	     uuid_data,
	     16 ) == NULL )
	{
		goto on_error;
	}
	if( memory_copy(
	     superblock->volume_label,
	     "testvol",
	     7 ) == NULL )
	{
		goto on_error;
	}
	if( memory_copy(
	     superblock->last_mount_path,
	     "/mnt/test",
	     9 ) == NULL )
	{
		goto on_error;
	}
	/* Block 2 (offset 2048): group descriptor 0
	 */
	group_desc = (fsext_group_descriptor_ext4_t *) &( image_data[ 2048 ] );

	byte_stream_copy_from_uint32_little_endian(
	 group_desc->inode_table_block_number_lower,
	 3 );

	/* Inode 2: root directory (block 7)
	 */
	inode = (fsext_inode_ext4_t *) &( image_data[ inode_table_offset + ( 1 * 256 ) ] );

	byte_stream_copy_from_uint16_little_endian(
	 inode->file_mode,
	 LIBFSEXT_FILE_TYPE_DIRECTORY | 0755 );
	byte_stream_copy_from_uint32_little_endian(
	 inode->data_size_lower,
	 1024 );
	byte_stream_copy_from_uint32_little_endian(
	 inode->access_time,
	 1700000010 );
	byte_stream_copy_from_uint32_little_endian(
	 inode->inode_change_time,
	 1700000020 );
	byte_stream_copy_from_uint32_little_endian(
	 inode->modification_time,
	 1700000030 );
	byte_stream_copy_from_uint16_little_endian(
	 inode->links_count,
	 3 );
	byte_stream_copy_from_uint32_little_endian(
	 inode->flags,
	 LIBFSEXT_INODE_FLAG_HAS_EXTENTS );
	byte_stream_copy_from_uint32_little_endian(
	 inode->file_acl_block_number_lower,
	 11 );
	byte_stream_copy_from_uint16_little_endian(
	 inode->extended_inode_size,
	 28 );
	byte_stream_copy_from_uint32_little_endian(
	 inode->creation_time,
	 1700000005 );

	fsext_test_tools_write_single_extent(
	 inode,
	 7 );

	/* Inode 6: whiteout-like 0xe000 mode (for mount_file_entry 0xe000 -> S_IFREG mapping)
	 */
	inode = (fsext_inode_ext4_t *) &( image_data[ inode_table_offset + ( 5 * 256 ) ] );

	byte_stream_copy_from_uint16_little_endian(
	 inode->file_mode,
	 0xe1a4 );
	byte_stream_copy_from_uint16_little_endian(
	 inode->links_count,
	 1 );

	/* Inode 7: regular file without creation time (extended_inode_size = 0)
	 */
	inode = (fsext_inode_ext4_t *) &( image_data[ inode_table_offset + ( 6 * 256 ) ] );

	byte_stream_copy_from_uint16_little_endian(
	 inode->file_mode,
	 LIBFSEXT_FILE_TYPE_REGULAR_FILE | 0644 );
	byte_stream_copy_from_uint32_little_endian(
	 inode->data_size_lower,
	 16 );
	byte_stream_copy_from_uint32_little_endian(
	 inode->access_time,
	 1700000010 );
	byte_stream_copy_from_uint32_little_endian(
	 inode->inode_change_time,
	 1700000020 );
	byte_stream_copy_from_uint32_little_endian(
	 inode->modification_time,
	 1700000030 );
	byte_stream_copy_from_uint16_little_endian(
	 inode->links_count,
	 1 );
	byte_stream_copy_from_uint32_little_endian(
	 inode->flags,
	 LIBFSEXT_INODE_FLAG_HAS_EXTENTS );

	fsext_test_tools_write_single_extent(
	 inode,
	 8 );

	/* Inode 8: empty (all zeros)
	 */

	/* Inode 9: socket
	 */
	inode = (fsext_inode_ext4_t *) &( image_data[ inode_table_offset + ( 8 * 256 ) ] );

	byte_stream_copy_from_uint16_little_endian(
	 inode->file_mode,
	 0xc1ff );
	byte_stream_copy_from_uint16_little_endian(
	 inode->links_count,
	 1 );

	/* Inode 10: FIFO
	 */
	inode = (fsext_inode_ext4_t *) &( image_data[ inode_table_offset + ( 9 * 256 ) ] );

	byte_stream_copy_from_uint16_little_endian(
	 inode->file_mode,
	 0x11a4 );
	byte_stream_copy_from_uint16_little_endian(
	 inode->links_count,
	 1 );

	/* Inode 11: block device (8, 1)
	 */
	inode = (fsext_inode_ext4_t *) &( image_data[ inode_table_offset + ( 10 * 256 ) ] );

	byte_stream_copy_from_uint16_little_endian(
	 inode->file_mode,
	 0x61a4 );
	byte_stream_copy_from_uint16_little_endian(
	 inode->links_count,
	 1 );
	byte_stream_copy_from_uint32_little_endian(
	 inode->data_reference,
	 0x0801 );

	/* Inode 12: regular file with data (block 8), creation time, and inline xattr
	 */
	inode = (fsext_inode_ext4_t *) &( image_data[ inode_table_offset + ( 11 * 256 ) ] );

	byte_stream_copy_from_uint16_little_endian(
	 inode->file_mode,
	 LIBFSEXT_FILE_TYPE_REGULAR_FILE | 0777 );
	byte_stream_copy_from_uint32_little_endian(
	 inode->data_size_lower,
	 16 );
	byte_stream_copy_from_uint32_little_endian(
	 inode->access_time,
	 1700000010 );
	byte_stream_copy_from_uint32_little_endian(
	 inode->inode_change_time,
	 1700000020 );
	byte_stream_copy_from_uint32_little_endian(
	 inode->modification_time,
	 1700000030 );
	byte_stream_copy_from_uint16_little_endian(
	 inode->links_count,
	 1 );
	byte_stream_copy_from_uint32_little_endian(
	 inode->flags,
	 LIBFSEXT_INODE_FLAG_HAS_EXTENTS );
	byte_stream_copy_from_uint32_little_endian(
	 inode->file_acl_block_number_lower,
	 11 );
	byte_stream_copy_from_uint16_little_endian(
	 inode->extended_inode_size,
	 28 );
	byte_stream_copy_from_uint32_little_endian(
	 inode->creation_time,
	 1700000005 );

	fsext_test_tools_write_single_extent(
	 inode,
	 8 );

	/* Inline xattr inside inode 12 at offset 128 + 28 = 156
	 */
	inline_attr_area = &( image_data[ inode_table_offset + ( 11 * 256 ) + 156 ] );

	byte_stream_copy_from_uint32_little_endian(
	 inline_attr_area,
	 0xea020000UL );

	attr_entry = (fsext_attributes_entry_t *) &( inline_attr_area[ 4 ] );

	attr_entry->name_size  = 4;
	attr_entry->name_index = 1;
	byte_stream_copy_from_uint16_little_endian(
	 attr_entry->value_data_offset,
	 32 );
	byte_stream_copy_from_uint32_little_endian(
	 attr_entry->value_data_size,
	 6 );

	if( memory_copy(
	     &( inline_attr_area[ 4 + 16 ] ),
	     "inl1",
	     4 ) == NULL )
	{
		goto on_error;
	}
	if( memory_copy(
	     &( inline_attr_area[ 4 + 32 ] ),
	     "val123",
	     6 ) == NULL )
	{
		goto on_error;
	}
	/* Inode 13: subdirectory dir1 (block 9)
	 */
	inode = (fsext_inode_ext4_t *) &( image_data[ inode_table_offset + ( 12 * 256 ) ] );

	byte_stream_copy_from_uint16_little_endian(
	 inode->file_mode,
	 LIBFSEXT_FILE_TYPE_DIRECTORY | 0755 );
	byte_stream_copy_from_uint32_little_endian(
	 inode->data_size_lower,
	 1024 );
	byte_stream_copy_from_uint16_little_endian(
	 inode->links_count,
	 2 );
	byte_stream_copy_from_uint32_little_endian(
	 inode->flags,
	 LIBFSEXT_INODE_FLAG_HAS_EXTENTS );

	fsext_test_tools_write_single_extent(
	 inode,
	 9 );

	/* Inode 14: inline symbolic link -> "/file1"
	 */
	inode = (fsext_inode_ext4_t *) &( image_data[ inode_table_offset + ( 13 * 256 ) ] );

	byte_stream_copy_from_uint16_little_endian(
	 inode->file_mode,
	 LIBFSEXT_FILE_TYPE_SYMBOLIC_LINK | 0777 );
	byte_stream_copy_from_uint32_little_endian(
	 inode->data_size_lower,
	 6 );
	byte_stream_copy_from_uint16_little_endian(
	 inode->links_count,
	 1 );

	if( memory_copy(
	     inode->data_reference,
	     "/file1",
	     6 ) == NULL )
	{
		goto on_error;
	}
	/* Inode 15: char device (1, 3)
	 */
	inode = (fsext_inode_ext4_t *) &( image_data[ inode_table_offset + ( 14 * 256 ) ] );

	byte_stream_copy_from_uint16_little_endian(
	 inode->file_mode,
	 LIBFSEXT_FILE_TYPE_CHARACTER_DEVICE | 0666 );
	byte_stream_copy_from_uint16_little_endian(
	 inode->links_count,
	 1 );
	byte_stream_copy_from_uint32_little_endian(
	 inode->data_reference,
	 0x0103 );

	/* Inode 16: nested regular file (block 10) with deletion time
	 */
	inode = (fsext_inode_ext4_t *) &( image_data[ inode_table_offset + ( 15 * 256 ) ] );

	byte_stream_copy_from_uint16_little_endian(
	 inode->file_mode,
	 LIBFSEXT_FILE_TYPE_REGULAR_FILE | 0644 );
	byte_stream_copy_from_uint32_little_endian(
	 inode->data_size_lower,
	 7 );
	byte_stream_copy_from_uint32_little_endian(
	 inode->deletion_time,
	 1700000200 );
	byte_stream_copy_from_uint16_little_endian(
	 inode->links_count,
	 1 );
	byte_stream_copy_from_uint32_little_endian(
	 inode->flags,
	 LIBFSEXT_INODE_FLAG_HAS_EXTENTS );

	fsext_test_tools_write_single_extent(
	 inode,
	 10 );

	/* Block 7: root directory entries
	 */
	block_data = &( image_data[ 7 * 1024 ] );

	if( fsext_test_tools_write_directory_entry(
	     block_data,
	     0,
	     2,
	     12,
	     ".",
	     1,
	     2 ) != 1 )
	{
		goto on_error;
	}
	if( fsext_test_tools_write_directory_entry(
	     block_data,
	     12,
	     2,
	     12,
	     "..",
	     2,
	     2 ) != 1 )
	{
		goto on_error;
	}
	if( fsext_test_tools_write_directory_entry(
	     block_data,
	     24,
	     12,
	     16,
	     "file1",
	     5,
	     1 ) != 1 )
	{
		goto on_error;
	}
	if( fsext_test_tools_write_directory_entry(
	     block_data,
	     40,
	     13,
	     16,
	     "dir1",
	     4,
	     2 ) != 1 )
	{
		goto on_error;
	}
	if( fsext_test_tools_write_directory_entry(
	     block_data,
	     56,
	     14,
	     16,
	     "link1",
	     5,
	     7 ) != 1 )
	{
		goto on_error;
	}
	if( fsext_test_tools_write_directory_entry(
	     block_data,
	     72,
	     15,
	     16,
	     "dev1",
	     4,
	     3 ) != 1 )
	{
		goto on_error;
	}
	if( fsext_test_tools_write_directory_entry(
	     block_data,
	     88,
	     11,
	     16,
	     "blk1",
	     4,
	     4 ) != 1 )
	{
		goto on_error;
	}
	if( fsext_test_tools_write_directory_entry(
	     block_data,
	     104,
	     10,
	     16,
	     "fifo1",
	     5,
	     5 ) != 1 )
	{
		goto on_error;
	}
	if( fsext_test_tools_write_directory_entry(
	     block_data,
	     120,
	     9,
	     16,
	     "sock1",
	     5,
	     6 ) != 1 )
	{
		goto on_error;
	}
	if( fsext_test_tools_write_directory_entry(
	     block_data,
	     136,
	     7,
	     16,
	     "ext2f",
	     5,
	     1 ) != 1 )
	{
		goto on_error;
	}
	if( fsext_test_tools_write_directory_entry(
	     block_data,
	     152,
	     6,
	     1024 - 152,
	     "wout1",
	     5,
	     1 ) != 1 )
	{
		goto on_error;
	}
	/* Block 8: file1 content
	 */
	if( memory_copy(
	     &( image_data[ 8 * 1024 ] ),
	     "Hello ext4 world",
	     16 ) == NULL )
	{
		goto on_error;
	}
	/* Block 9: dir1 entries
	 */
	block_data = &( image_data[ 9 * 1024 ] );

	if( fsext_test_tools_write_directory_entry(
	     block_data,
	     0,
	     13,
	     12,
	     ".",
	     1,
	     2 ) != 1 )
	{
		goto on_error;
	}
	if( fsext_test_tools_write_directory_entry(
	     block_data,
	     12,
	     2,
	     12,
	     "..",
	     2,
	     2 ) != 1 )
	{
		goto on_error;
	}
	if( fsext_test_tools_write_directory_entry(
	     block_data,
	     24,
	     16,
	     1024 - 24,
	     "nested1",
	     7,
	     1 ) != 1 )
	{
		goto on_error;
	}
	/* Block 10: nested1 content
	 */
	if( memory_copy(
	     &( image_data[ 10 * 1024 ] ),
	     "Nested!",
	     7 ) == NULL )
	{
		goto on_error;
	}
	/* Block 11: external extended attributes block for inode 12
	 */
	block_data  = &( image_data[ 11 * 1024 ] );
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
	 6 );

	if( memory_copy(
	     &( block_data[ 32 + 16 ] ),
	     "ext1",
	     4 ) == NULL )
	{
		goto on_error;
	}
	if( memory_copy(
	     &( block_data[ 128 ] ),
	     "extval",
	     6 ) == NULL )
	{
		goto on_error;
	}
	return( image_data );

on_error:
	if( image_data != NULL )
	{
		memory_free(
		 image_data );
	}
	return( NULL );
}

/* Writes the synthetic ext4 image to a file on disk
 * Returns 1 if successful or -1 on error
 */
int fsext_test_tools_write_ext4_image_file(
     const char *filename )
{
	FILE *file_stream   = NULL;
	uint8_t *image_data = NULL;
	size_t write_count  = 0;

	if( filename == NULL )
	{
		return( -1 );
	}
	image_data = fsext_test_tools_generate_ext4_image();

	if( image_data == NULL )
	{
		return( -1 );
	}
	file_stream = file_stream_open(
	               filename,
	               FILE_STREAM_BINARY_OPEN_WRITE );

	if( file_stream == NULL )
	{
		memory_free(
		 image_data );

		return( -1 );
	}
	write_count = file_stream_write(
	               file_stream,
	               image_data,
	               FSEXT_TEST_TOOLS_IMAGE_SIZE );

	memory_free(
	 image_data );

	if( file_stream_close(
	     file_stream ) != 0 )
	{
		return( -1 );
	}
	if( write_count != (size_t) FSEXT_TEST_TOOLS_IMAGE_SIZE )
	{
		return( -1 );
	}
	return( 1 );
}
