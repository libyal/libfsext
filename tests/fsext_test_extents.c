/*
 * Library extents type test program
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

#include "../libfsext/libfsext_extent.h"
#include "../libfsext/libfsext_extents.h"
#include "../libfsext/libfsext_extents_header.h"
#include "../libfsext/libfsext_io_handle.h"

/* Consists of an extents header with one extent,
 * one extent and an extents footer
 */
uint8_t fsext_test_extents_data1[ 28 ] = {
	0x0a, 0xf3, 0x01, 0x00, 0x04, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x11, 0x00, 0x00, 0x00,
	0xde, 0xad, 0xbe, 0xef };

/* Consists of an extents header with two extents,
 * two extents and an extents footer
 */
uint8_t fsext_test_extents_data2[ 40 ] = {
	0x0a, 0xf3, 0x02, 0x00, 0x04, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x05, 0x00, 0x00, 0x00,
	0x04, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x08, 0x00, 0x00, 0x00,
	0xde, 0xad, 0xbe, 0xef };

/* Consists of an extents header with one extent and one extent,
 * as stored in the data reference of an inode
 */
uint8_t fsext_test_extents_data3[ 60 ] = {
	0x0a, 0xf3, 0x01, 0x00, 0x04, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x21, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };

/* Consists of an extents header with a depth value out of bounds
 * and one extent
 */
uint8_t fsext_test_extents_data4[ 28 ] = {
	0x0a, 0xf3, 0x01, 0x00, 0x04, 0x00, 0x06, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x11, 0x00, 0x00, 0x00,
	0xde, 0xad, 0xbe, 0xef };

/* Consists of an extents header with a number of extents
 * value out of bounds
 */
uint8_t fsext_test_extents_data5[ 36 ] = {
	0x0a, 0xf3, 0x03, 0x00, 0x04, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x05, 0x00, 0x00, 0x00,
	0x04, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x08, 0x00, 0x00, 0x00 };

/* Consists of an extents header with a depth of 1
 * and one extent index
 */
uint8_t fsext_test_extents_data6[ 28 ] = {
	0x0a, 0xf3, 0x01, 0x00, 0x04, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x05, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0xde, 0xad, 0xbe, 0xef };

/* Buffer of the size of one block (4096 bytes)
 * to be filled with extents data
 */
uint8_t fsext_test_extents_data4096[ 4096 ];

#if defined( __GNUC__ ) && !defined( LIBFSEXT_DLL_IMPORT )

/* Tests the libfsext_extents_get_last_extent function
 * Returns 1 if successful or 0 if not
 */
int fsext_test_extents_get_last_extent(
     void )
{
	libcdata_array_t *extents_array = NULL;
	libcerror_error_t *error        = NULL;
	libfsext_extent_t *extent1      = NULL;
	libfsext_extent_t *extent2      = NULL;
	libfsext_extent_t *last_extent  = NULL;
	int entry_index                 = 0;
	int result                      = 0;

	/* Setup
	 */
	result = libcdata_array_initialize(
	          &extents_array,
	          0,
	          NULL );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSEXT_TEST_ASSERT_IS_NOT_NULL(
	 "extents_array",
	 extents_array );

	/* Test regular cases
	 */
	result = libfsext_extents_get_last_extent(
	          extents_array,
	          &last_extent,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSEXT_TEST_ASSERT_IS_NULL(
	 "last_extent",
	 last_extent );

	FSEXT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsext_extent_initialize(
	          &extent1,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSEXT_TEST_ASSERT_IS_NOT_NULL(
	 "extent1",
	 extent1 );

	FSEXT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsext_extent_initialize(
	          &extent2,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSEXT_TEST_ASSERT_IS_NOT_NULL(
	 "extent2",
	 extent2 );

	FSEXT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libcdata_array_append_entry(
	          extents_array,
	          &entry_index,
	          (intptr_t *) extent1,
	          NULL );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libcdata_array_append_entry(
	          extents_array,
	          &entry_index,
	          (intptr_t *) extent2,
	          NULL );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsext_extents_get_last_extent(
	          extents_array,
	          &last_extent,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSEXT_TEST_ASSERT_EQUAL_UINT64(
	 "last extent",
	 (uint64_t) (intptr_t) last_extent,
	 (uint64_t) (intptr_t) extent2 );

	result = libcdata_array_empty(
	          extents_array,
	          (int (*)(intptr_t **, libcerror_error_t **)) &libfsext_extent_free,
	          NULL );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test error cases
	 */
	result = libfsext_extents_get_last_extent(
	          extents_array,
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

	result = libfsext_extents_get_last_extent(
	          NULL,
	          &last_extent,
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
	result = libcdata_array_free(
	          &extents_array,
	          (int (*)(intptr_t **, libcerror_error_t **)) &libfsext_extent_free,
	          NULL );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSEXT_TEST_ASSERT_IS_NULL(
	 "extents_array",
	 extents_array );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( extent1 != NULL )
	{
		libfsext_extent_free(
		 &extent1,
		 NULL );
	}
	if( extent2 != NULL )
	{
		libfsext_extent_free(
		 &extent2,
		 NULL );
	}
	if( extents_array != NULL )
	{
		libcdata_array_free(
		 &extents_array,
		 (int (*)(intptr_t **, libcerror_error_t **)) &libfsext_extent_free,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfsext_extents_read_inode_data_reference function
 * Returns 1 if successful or 0 if not
 */
int fsext_test_extents_read_inode_data_reference(
     void )
{
	libcdata_array_t *extents_array = NULL;
	libcerror_error_t *error        = NULL;
	libfsext_extent_t *extent       = NULL;
	libfsext_io_handle_t *io_handle = NULL;
	int number_of_extents           = 0;
	int result                      = 0;

#if defined( HAVE_FSEXT_TEST_MEMORY )
	int number_of_malloc_fail_tests = 6;
	int test_number                 = 0;
#endif

	/* Setup
	 */
	result = libcdata_array_initialize(
	          &extents_array,
	          0,
	          NULL );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSEXT_TEST_ASSERT_IS_NOT_NULL(
	 "extents_array",
	 extents_array );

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

	io_handle->block_size = 4096;

	/* Test regular cases
	 */
	result = libfsext_extents_read_inode_data_reference(
	          extents_array,
	          io_handle,
	          NULL,
	          2,
	          fsext_test_extents_data3,
	          60,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSEXT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libcdata_array_get_number_of_entries(
	          extents_array,
	          &number_of_extents,
	          NULL );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "number of extents",
	 number_of_extents,
	 2 );

	FSEXT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libcdata_array_get_entry_by_index(
	          extents_array,
	          0,
	          (intptr_t **) &extent,
	          NULL );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSEXT_TEST_ASSERT_IS_NOT_NULL(
	 "extent",
	 extent );

	FSEXT_TEST_ASSERT_EQUAL_UINT32(
	 "logical block number",
	 extent->logical_block_number,
	 0 );

	FSEXT_TEST_ASSERT_EQUAL_UINT64(
	 "number of blocks",
	 extent->number_of_blocks,
	 (uint64_t) 1 );

	FSEXT_TEST_ASSERT_EQUAL_UINT64(
	 "physical block number",
	 extent->physical_block_number,
	 (uint64_t) 0x21 );

	result = libcdata_array_get_entry_by_index(
	          extents_array,
	          1,
	          (intptr_t **) &extent,
	          NULL );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSEXT_TEST_ASSERT_IS_NOT_NULL(
	 "extent",
	 extent );

	FSEXT_TEST_ASSERT_EQUAL_UINT32(
	 "logical block number",
	 extent->logical_block_number,
	 1 );

	FSEXT_TEST_ASSERT_EQUAL_UINT64(
	 "number of blocks",
	 extent->number_of_blocks,
	 (uint64_t) 1 );

	FSEXT_TEST_ASSERT_EQUAL_UINT32(
	 "range flags",
	 extent->range_flags,
	 LIBFSEXT_EXTENT_FLAG_IS_SPARSE );

	result = libcdata_array_empty(
	          extents_array,
	          (int (*)(intptr_t **, libcerror_error_t **)) &libfsext_extent_free,
	          NULL );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test error cases
	 */
	result = libfsext_extents_read_inode_data_reference(
	          NULL,
	          io_handle,
	          NULL,
	          2,
	          fsext_test_extents_data3,
	          60,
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

	result = libfsext_extents_read_inode_data_reference(
	          extents_array,
	          NULL,
	          NULL,
	          2,
	          fsext_test_extents_data3,
	          60,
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

	io_handle->block_size = 0;

	result = libfsext_extents_read_inode_data_reference(
	          extents_array,
	          io_handle,
	          NULL,
	          2,
	          fsext_test_extents_data3,
	          60,
	          &error );

	io_handle->block_size = 4096;

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSEXT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsext_extents_read_inode_data_reference(
	          extents_array,
	          io_handle,
	          NULL,
	          2,
	          NULL,
	          60,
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

	result = libfsext_extents_read_inode_data_reference(
	          extents_array,
	          io_handle,
	          NULL,
	          2,
	          fsext_test_extents_data3,
	          8,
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

	result = libfsext_extents_read_inode_data_reference(
	          extents_array,
	          io_handle,
	          NULL,
	          2,
	          fsext_test_extents_data3,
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

#if defined( HAVE_FSEXT_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test libfsext_extents_read_inode_data_reference with malloc failing
		 */
		fsext_test_malloc_attempts_before_fail = test_number;

		result = libfsext_extents_read_inode_data_reference(
		          extents_array,
		          io_handle,
		          NULL,
		          2,
		          fsext_test_extents_data3,
		          60,
		          &error );

		if( fsext_test_malloc_attempts_before_fail != -1 )
		{
			fsext_test_malloc_attempts_before_fail = -1;

			result = libcdata_array_empty(
			          extents_array,
			          (int (*)(intptr_t **, libcerror_error_t **)) &libfsext_extent_free,
			          NULL );

			FSEXT_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );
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
	result = libfsext_io_handle_free(
	          &io_handle,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSEXT_TEST_ASSERT_IS_NULL(
	 "io_handle",
	 io_handle );

	FSEXT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libcdata_array_free(
	          &extents_array,
	          (int (*)(intptr_t **, libcerror_error_t **)) &libfsext_extent_free,
	          NULL );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSEXT_TEST_ASSERT_IS_NULL(
	 "extents_array",
	 extents_array );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( io_handle != NULL )
	{
		libfsext_io_handle_free(
		 &io_handle,
		 NULL );
	}
	if( extents_array != NULL )
	{
		libcdata_array_free(
		 &extents_array,
		 (int (*)(intptr_t **, libcerror_error_t **)) &libfsext_extent_free,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfsext_extents_read_data function
 * Returns 1 if successful or 0 if not
 */
int fsext_test_extents_read_data(
     void )
{
	libcdata_array_t *extents_array = NULL;
	libcerror_error_t *error        = NULL;
	libfsext_extent_t *extent       = NULL;
	libfsext_io_handle_t *io_handle = NULL;
	int number_of_extents           = 0;
	int result                      = 0;

#if defined( HAVE_FSEXT_TEST_MEMORY )
	int number_of_malloc_fail_tests = 6;
	int test_number                 = 0;
#endif

	/* Setup
	 */
	result = libcdata_array_initialize(
	          &extents_array,
	          0,
	          NULL );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSEXT_TEST_ASSERT_IS_NOT_NULL(
	 "extents_array",
	 extents_array );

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

	io_handle->block_size = 4096;

	/* Test regular cases
	 */
	result = libfsext_extents_read_data(
	          extents_array,
	          io_handle,
	          NULL,
	          2,
	          fsext_test_extents_data1,
	          28,
	          6,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSEXT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libcdata_array_get_number_of_entries(
	          extents_array,
	          &number_of_extents,
	          NULL );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "number of extents",
	 number_of_extents,
	 1 );

	FSEXT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libcdata_array_get_entry_by_index(
	          extents_array,
	          0,
	          (intptr_t **) &extent,
	          NULL );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSEXT_TEST_ASSERT_IS_NOT_NULL(
	 "extent",
	 extent );

	FSEXT_TEST_ASSERT_EQUAL_UINT32(
	 "logical block number",
	 extent->logical_block_number,
	 0 );

	FSEXT_TEST_ASSERT_EQUAL_UINT64(
	 "number of blocks",
	 extent->number_of_blocks,
	 (uint64_t) 1 );

	FSEXT_TEST_ASSERT_EQUAL_UINT64(
	 "physical block number",
	 extent->physical_block_number,
	 (uint64_t) 0x11 );

	result = libcdata_array_empty(
	          extents_array,
	          (int (*)(intptr_t **, libcerror_error_t **)) &libfsext_extent_free,
	          NULL );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test regular case with a gap
	 */
	result = libfsext_extents_read_data(
	          extents_array,
	          io_handle,
	          NULL,
	          0,
	          fsext_test_extents_data2,
	          40,
	          6,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSEXT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libcdata_array_get_number_of_entries(
	          extents_array,
	          &number_of_extents,
	          NULL );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "number of extents",
	 number_of_extents,
	 3 );

	FSEXT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libcdata_array_get_entry_by_index(
	          extents_array,
	          1,
	          (intptr_t **) &extent,
	          NULL );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSEXT_TEST_ASSERT_IS_NOT_NULL(
	 "extent",
	 extent );

	FSEXT_TEST_ASSERT_EQUAL_UINT32(
	 "logical block number",
	 extent->logical_block_number,
	 1 );

	FSEXT_TEST_ASSERT_EQUAL_UINT64(
	 "number of blocks",
	 extent->number_of_blocks,
	 (uint64_t) 3 );

	FSEXT_TEST_ASSERT_EQUAL_UINT32(
	 "range flags",
	 extent->range_flags,
	 LIBFSEXT_EXTENT_FLAG_IS_SPARSE );

	result = libcdata_array_empty(
	          extents_array,
	          (int (*)(intptr_t **, libcerror_error_t **)) &libfsext_extent_free,
	          NULL );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test error cases
	 */
	result = libfsext_extents_read_data(
	          extents_array,
	          NULL,
	          NULL,
	          2,
	          fsext_test_extents_data1,
	          28,
	          6,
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

	io_handle->block_size = 0;

	result = libfsext_extents_read_data(
	          extents_array,
	          io_handle,
	          NULL,
	          2,
	          fsext_test_extents_data1,
	          28,
	          6,
	          &error );

	io_handle->block_size = 4096;

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSEXT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsext_extents_read_data(
	          extents_array,
	          io_handle,
	          NULL,
	          2,
	          NULL,
	          28,
	          6,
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

	result = libfsext_extents_read_data(
	          extents_array,
	          io_handle,
	          NULL,
	          2,
	          fsext_test_extents_data1,
	          8,
	          6,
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

	result = libfsext_extents_read_data(
	          extents_array,
	          io_handle,
	          NULL,
	          2,
	          fsext_test_extents_data1,
	          (size_t) SSIZE_MAX + 1,
	          6,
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

	/* Test error case where the depth is out of bounds
	 */
	result = libfsext_extents_read_data(
	          extents_array,
	          io_handle,
	          NULL,
	          2,
	          fsext_test_extents_data4,
	          28,
	          6,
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

	/* Test error case where the number of extents is out of bounds
	 */
	result = libfsext_extents_read_data(
	          extents_array,
	          io_handle,
	          NULL,
	          2,
	          fsext_test_extents_data5,
	          36,
	          6,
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

	/* Test error case with a depth value of 1
	 * and a NULL file IO handle
	 */
	result = libfsext_extents_read_data(
	          extents_array,
	          io_handle,
	          NULL,
	          2,
	          fsext_test_extents_data6,
	          28,
	          6,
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
		/* Test libfsext_extents_read_data with malloc failing
		 */
		fsext_test_malloc_attempts_before_fail = test_number;

		result = libfsext_extents_read_data(
		          extents_array,
		          io_handle,
		          NULL,
		          2,
		          fsext_test_extents_data1,
		          28,
		          6,
		          &error );

		if( fsext_test_malloc_attempts_before_fail != -1 )
		{
			fsext_test_malloc_attempts_before_fail = -1;

			result = libcdata_array_empty(
			          extents_array,
			          (int (*)(intptr_t **, libcerror_error_t **)) &libfsext_extent_free,
			          NULL );

			FSEXT_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );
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
	result = libfsext_io_handle_free(
	          &io_handle,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSEXT_TEST_ASSERT_IS_NULL(
	 "io_handle",
	 io_handle );

	FSEXT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libcdata_array_free(
	          &extents_array,
	          (int (*)(intptr_t **, libcerror_error_t **)) &libfsext_extent_free,
	          NULL );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSEXT_TEST_ASSERT_IS_NULL(
	 "extents_array",
	 extents_array );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( io_handle != NULL )
	{
		libfsext_io_handle_free(
		 &io_handle,
		 NULL );
	}
	if( extents_array != NULL )
	{
		libcdata_array_free(
		 &extents_array,
		 (int (*)(intptr_t **, libcerror_error_t **)) &libfsext_extent_free,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfsext_extents_read_file_io_handle function
 * Returns 1 if successful or 0 if not
 */
int fsext_test_extents_read_file_io_handle(
     void )
{
	libcdata_array_t *extents_array  = NULL;
	libcerror_error_t *error         = NULL;
	libbfio_handle_t *file_io_handle = NULL;
	libfsext_extent_t *extent        = NULL;
	libfsext_io_handle_t *io_handle  = NULL;
	void *memcpy_result              = NULL;
	void *memset_result              = NULL;
	int number_of_extents            = 0;
	int result                       = 0;

#if defined( HAVE_FSEXT_TEST_MEMORY )
	int number_of_malloc_fail_tests  = 5;
	int test_number                  = 0;
#endif

	/* Setup
	 */
	result = libcdata_array_initialize(
	          &extents_array,
	          0,
	          NULL );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSEXT_TEST_ASSERT_IS_NOT_NULL(
	 "extents_array",
	 extents_array );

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

	io_handle->block_size = 4096;

	memset_result = memory_set(
	                 fsext_test_extents_data4096,
	                 0,
	                 sizeof( fsext_test_extents_data4096 ) );

	FSEXT_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	memcpy_result = memory_copy(
	                 fsext_test_extents_data4096,
	                 fsext_test_extents_data1,
	                 sizeof( fsext_test_extents_data1 ) );

	FSEXT_TEST_ASSERT_IS_NOT_NULL(
	 "memcpy_result",
	 memcpy_result );
	result = fsext_test_open_file_io_handle(
	          &file_io_handle,
	          fsext_test_extents_data4096,
	          sizeof( fsext_test_extents_data4096 ),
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

	/* Test regular cases
	 */
	result = libfsext_extents_read_file_io_handle(
	          extents_array,
	          io_handle,
	          file_io_handle,
	          2,
	          0,
	          6,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSEXT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libcdata_array_get_number_of_entries(
	          extents_array,
	          &number_of_extents,
	          NULL );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "number of extents",
	 number_of_extents,
	 1 );

	FSEXT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libcdata_array_get_entry_by_index(
	          extents_array,
	          0,
	          (intptr_t **) &extent,
	          NULL );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSEXT_TEST_ASSERT_IS_NOT_NULL(
	 "extent",
	 extent );

	FSEXT_TEST_ASSERT_EQUAL_UINT32(
	 "logical block number",
	 extent->logical_block_number,
	 0 );

	FSEXT_TEST_ASSERT_EQUAL_UINT64(
	 "number of blocks",
	 extent->number_of_blocks,
	 (uint64_t) 1 );

	FSEXT_TEST_ASSERT_EQUAL_UINT64(
	 "physical block number",
	 extent->physical_block_number,
	 (uint64_t) 0x11 );

	result = libcdata_array_empty(
	          extents_array,
	          (int (*)(intptr_t **, libcerror_error_t **)) &libfsext_extent_free,
	          NULL );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test error cases
	 */
	result = libfsext_extents_read_file_io_handle(
	          extents_array,
	          NULL,
	          file_io_handle,
	          2,
	          0,
	          6,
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

	io_handle->block_size = 0;

	result = libfsext_extents_read_file_io_handle(
	          extents_array,
	          io_handle,
	          file_io_handle,
	          2,
	          0,
	          6,
	          &error );

	io_handle->block_size = 4096;

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSEXT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsext_extents_read_file_io_handle(
	          extents_array,
	          io_handle,
	          NULL,
	          2,
	          0,
	          6,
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

	result = libfsext_extents_read_file_io_handle(
	          extents_array,
	          io_handle,
	          file_io_handle,
	          2,
	          8192,
	          6,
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
		/* Test libfsext_extents_read_file_io_handle with malloc failing
		 */
		fsext_test_malloc_attempts_before_fail = test_number;

		result = libfsext_extents_read_file_io_handle(
		          extents_array,
		          io_handle,
		          file_io_handle,
		          2,
		          0,
		          6,
		          &error );

		if( fsext_test_malloc_attempts_before_fail != -1 )
		{
			fsext_test_malloc_attempts_before_fail = -1;

			result = libcdata_array_empty(
			          extents_array,
			          (int (*)(intptr_t **, libcerror_error_t **)) &libfsext_extent_free,
			          NULL );

			FSEXT_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );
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
	result = fsext_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FSEXT_TEST_ASSERT_IS_NULL(
	 "file_io_handle",
	 file_io_handle );

	FSEXT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsext_io_handle_free(
	          &io_handle,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSEXT_TEST_ASSERT_IS_NULL(
	 "io_handle",
	 io_handle );

	FSEXT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libcdata_array_free(
	          &extents_array,
	          (int (*)(intptr_t **, libcerror_error_t **)) &libfsext_extent_free,
	          NULL );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSEXT_TEST_ASSERT_IS_NULL(
	 "extents_array",
	 extents_array );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( io_handle != NULL )
	{
		libfsext_io_handle_free(
		 &io_handle,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		fsext_test_close_file_io_handle(
		 &file_io_handle,
		 NULL );
	}
	if( extents_array != NULL )
	{
		libcdata_array_free(
		 &extents_array,
		 (int (*)(intptr_t **, libcerror_error_t **)) &libfsext_extent_free,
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
	 "libfsext_extents_get_last_extent",
	 fsext_test_extents_get_last_extent );

	FSEXT_TEST_RUN(
	 "libfsext_extents_read_inode_data_reference",
	 fsext_test_extents_read_inode_data_reference );

	FSEXT_TEST_RUN(
	 "libfsext_extents_read_data",
	 fsext_test_extents_read_data );

	FSEXT_TEST_RUN(
	 "libfsext_extents_read_file_io_handle",
	 fsext_test_extents_read_file_io_handle );

#endif /* defined( __GNUC__ ) && !defined( LIBFSEXT_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBFSEXT_DLL_IMPORT )

on_error:
	return( EXIT_FAILURE );

#endif
}
