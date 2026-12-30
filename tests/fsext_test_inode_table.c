/*
 * Library inode_table type test program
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

#include "../libfsext/libfsext_group_descriptor.h"
#include "../libfsext/libfsext_inode.h"
#include "../libfsext/libfsext_inode_table.h"
#include "../libfsext/libfsext_io_handle.h"
#include "../libfsext/libfsext_libcdata.h"
#include "../libfsext/libfsext_superblock.h"

uint8_t fsext_test_inode_table_inode_data1[ 128 ] = {
	0xed, 0x41, 0x00, 0x00, 0x00, 0x04, 0x00, 0x00, 0xb4, 0x69, 0x47, 0x55, 0xb4, 0x69, 0x47, 0x55,
	0xb4, 0x69, 0x47, 0x55, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x03, 0x00, 0x02, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };

#if defined( __GNUC__ ) && !defined( LIBFSEXT_DLL_IMPORT )

/* Tests the libfsext_inode_table_initialize function
 * Returns 1 if successful or 0 if not
 */
int fsext_test_inode_table_initialize(
     void )
{
	libcdata_array_t *group_descriptors_array     = NULL;
	libcerror_error_t *error                      = NULL;
	libfsext_group_descriptor_t *group_descriptor = NULL;
	libfsext_inode_table_t *inode_table           = NULL;
	libfsext_io_handle_t *io_handle               = NULL;
	libfsext_superblock_t *superblock             = NULL;
	int entry_index                               = 0;
	int result                                    = 0;

#if defined( HAVE_FSEXT_TEST_MEMORY )
	int number_of_malloc_fail_tests               = 5;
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

	FSEXT_TEST_ASSERT_IS_NOT_NULL(
	 "io_handle",
	 io_handle );

	FSEXT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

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

	FSEXT_TEST_ASSERT_IS_NOT_NULL(
	 "superblock",
	 superblock );

	FSEXT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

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

	FSEXT_TEST_ASSERT_IS_NOT_NULL(
	 "group_descriptors_array",
	 group_descriptors_array );

	FSEXT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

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

	/* Test regular cases: custom inode_size and format versions 2, 3, 4
	 */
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

	FSEXT_TEST_ASSERT_IS_NOT_NULL(
	 "inode_table",
	 inode_table );

	FSEXT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsext_inode_table_free(
	          &inode_table,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSEXT_TEST_ASSERT_IS_NULL(
	 "inode_table",
	 inode_table );

	FSEXT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsext_inode_table_initialize(
	          &inode_table,
	          256,
	          io_handle,
	          superblock,
	          group_descriptors_array,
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

	/* Test unsupported inode size
	 */
	result = libfsext_inode_table_initialize(
	          &inode_table,
	          0,
	          io_handle,
	          superblock,
	          group_descriptors_array,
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
	result = libfsext_inode_table_initialize(
	          NULL,
	          128,
	          io_handle,
	          superblock,
	          group_descriptors_array,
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

	inode_table = (libfsext_inode_table_t *) 0x12345678UL;

	result = libfsext_inode_table_initialize(
	          &inode_table,
	          128,
	          io_handle,
	          superblock,
	          group_descriptors_array,
	          &error );

	inode_table = NULL;

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSEXT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsext_inode_table_initialize(
	          &inode_table,
	          128,
	          NULL,
	          superblock,
	          group_descriptors_array,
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

	result = libfsext_inode_table_initialize(
	          &inode_table,
	          128,
	          io_handle,
	          NULL,
	          group_descriptors_array,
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

	superblock->block_size = 0;

	result = libfsext_inode_table_initialize(
	          &inode_table,
	          128,
	          io_handle,
	          superblock,
	          group_descriptors_array,
	          &error );

	superblock->block_size = 1024;

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSEXT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsext_inode_table_initialize(
	          &inode_table,
	          128,
	          io_handle,
	          superblock,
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

#if defined( HAVE_FSEXT_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test libfsext_inode_table_initialize with malloc failing
		 */
		fsext_test_malloc_attempts_before_fail = test_number;

		result = libfsext_inode_table_initialize(
		          &inode_table,
		          128,
		          io_handle,
		          superblock,
		          group_descriptors_array,
		          &error );

		if( fsext_test_malloc_attempts_before_fail != -1 )
		{
			fsext_test_malloc_attempts_before_fail = -1;

			if( inode_table != NULL )
			{
				libfsext_inode_table_free(
				 &inode_table,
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
			 "inode_table",
			 inode_table );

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
		/* Test libfsext_inode_table_initialize with memset failing
		 */
		fsext_test_memset_attempts_before_fail = test_number;

		result = libfsext_inode_table_initialize(
		          &inode_table,
		          128,
		          io_handle,
		          superblock,
		          group_descriptors_array,
		          &error );

		if( fsext_test_memset_attempts_before_fail != -1 )
		{
			fsext_test_memset_attempts_before_fail = -1;

			if( inode_table != NULL )
			{
				libfsext_inode_table_free(
				 &inode_table,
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
			 "inode_table",
			 inode_table );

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

/* Tests the libfsext_inode_table_free function
 * Returns 1 if successful or 0 if not
 */
int fsext_test_inode_table_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libfsext_inode_table_free(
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

/* Tests the libfsext_inode_table_get_inode_by_number function
 * Returns 1 if successful or 0 if not
 */
int fsext_test_inode_table_get_inode_by_number(
     void )
{
	uint8_t image_data[ 4096 ];

	libbfio_handle_t *file_io_handle              = NULL;
	libcdata_array_t *group_descriptors_array     = NULL;
	libcerror_error_t *error                      = NULL;
	libfsext_group_descriptor_t *group_descriptor = NULL;
	libfsext_inode_t *inode                       = NULL;
	libfsext_inode_table_t *inode_table           = NULL;
	libfsext_io_handle_t *io_handle               = NULL;
	libfsext_superblock_t *superblock             = NULL;
	void *memcpy_result                           = NULL;
	void *memset_result                           = NULL;
	int entry_index                               = 0;
	int result                                    = 0;

	/* Initialize test
	 */
	memset_result = memory_set(
	                 image_data,
	                 0,
	                 4096 );

	FSEXT_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	/* Place inode #2 at block 1 + 128 bytes
	 */
	memcpy_result = memory_copy(
	                 &( image_data[ 1024 + 128 ] ),
	                 fsext_test_inode_table_inode_data1,
	                 128 );

	FSEXT_TEST_ASSERT_IS_NOT_NULL(
	 "memcpy_result",
	 memcpy_result );

	result = fsext_test_open_file_io_handle(
	          &file_io_handle,
	          image_data,
	          4096,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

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

	/* Test regular cases
	 */
	result = libfsext_inode_table_get_inode_by_number(
	          inode_table,
	          file_io_handle,
	          2,
	          &inode,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSEXT_TEST_ASSERT_IS_NOT_NULL(
	 "inode",
	 inode );

	FSEXT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	FSEXT_TEST_ASSERT_EQUAL_UINT16(
	 "inode->file_mode",
	 inode->file_mode,
	 (uint16_t) 0x41ed );

	/* Test error cases
	 */
	result = libfsext_inode_table_get_inode_by_number(
	          NULL,
	          file_io_handle,
	          2,
	          &inode,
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

	result = libfsext_inode_table_get_inode_by_number(
	          inode_table,
	          file_io_handle,
	          0,
	          &inode,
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

	result = libfsext_inode_table_get_inode_by_number(
	          inode_table,
	          file_io_handle,
	          99,
	          &inode,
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
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( __GNUC__ ) && !defined( LIBFSEXT_DLL_IMPORT ) */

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
	 "libfsext_inode_table_initialize",
	 fsext_test_inode_table_initialize );

	FSEXT_TEST_RUN(
	 "libfsext_inode_table_free",
	 fsext_test_inode_table_free );

	FSEXT_TEST_RUN(
	 "libfsext_inode_table_get_inode_by_number",
	 fsext_test_inode_table_get_inode_by_number );

#endif /* defined( __GNUC__ ) && !defined( LIBFSEXT_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBFSEXT_DLL_IMPORT )

on_error:
	return( EXIT_FAILURE );

#endif
}
