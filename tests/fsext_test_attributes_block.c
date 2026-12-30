/*
 * Library attributes_block type test program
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

#include "../libfsext/libfsext_attribute_values.h"
#include "../libfsext/libfsext_attributes_block.h"

/* Consists of an attributes block header, one extended attributes entry
 * with name: 4 and a list terminator
 */
uint8_t fsext_test_attributes_block_data1[ 80 ] = {
	0x00, 0x00, 0x02, 0xea, 0x01, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x04, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x75, 0x73, 0x65, 0x72, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };

/* Consists of an attributes block header, one extended attributes entry
 * with name: 1 and value data: 3 and a list terminator
 */
uint8_t fsext_test_attributes_block_data2[ 80 ] = {
	0x00, 0x00, 0x02, 0xea, 0x01, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x01, 0x00, 0x22, 0x00, 0x00, 0x00, 0x00, 0x00, 0x03, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x78, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };

/* Buffer of the size of one block (4096 bytes)
 * to be filled with attributes block data
 */
uint8_t fsext_test_attributes_block_data3[ 4096 ];

#if defined( __GNUC__ ) && !defined( LIBFSEXT_DLL_IMPORT )

/* Tests the libfsext_attributes_block_read_header_data function
 * Returns 1 if successful or 0 if not
 */
int fsext_test_attributes_block_read_header_data(
     void )
{
	libcerror_error_t *error        = NULL;
	libfsext_io_handle_t *io_handle = NULL;
	int result                      = 0;

#if defined( HAVE_FSEXT_TEST_MEMORY )
	int number_of_malloc_fail_tests = 0;
	int number_of_memset_fail_tests = 0;
	int test_number                 = 0;
#endif

	/* Setup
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

	/* Test regular cases
	 */
	result = libfsext_attributes_block_read_header_data(
	          io_handle,
	          fsext_test_attributes_block_data1,
	          80,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSEXT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsext_attributes_block_read_header_data(
	          io_handle,
	          fsext_test_attributes_block_data1,
	          32,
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
	result = libfsext_attributes_block_read_header_data(
	          NULL,
	          fsext_test_attributes_block_data1,
	          80,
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

	result = libfsext_attributes_block_read_header_data(
	          io_handle,
	          NULL,
	          80,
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

	result = libfsext_attributes_block_read_header_data(
	          io_handle,
	          fsext_test_attributes_block_data1,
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

	result = libfsext_attributes_block_read_header_data(
	          io_handle,
	          fsext_test_attributes_block_data1,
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

	/* Test error case where the signature is invalid
	 */
	byte_stream_copy_from_uint32_little_endian(
	 fsext_test_attributes_block_data1,
	 0xffff0000 );

	result = libfsext_attributes_block_read_header_data(
	          io_handle,
	          fsext_test_attributes_block_data1,
	          80,
	          &error );

	byte_stream_copy_from_uint32_little_endian(
	 fsext_test_attributes_block_data1,
	 0xea020000 );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSEXT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test error case where the number of blocks is invalid
	 */
	byte_stream_copy_from_uint32_little_endian(
	 &( fsext_test_attributes_block_data1[ 8 ] ),
	 0 );

	result = libfsext_attributes_block_read_header_data(
	          io_handle,
	          fsext_test_attributes_block_data1,
	          80,
	          &error );

	byte_stream_copy_from_uint32_little_endian(
	 &( fsext_test_attributes_block_data1[ 8 ] ),
	 1 );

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
		/* Test libfsext_attributes_block_read_header_data with malloc failing
		 */
		fsext_test_malloc_attempts_before_fail = test_number;

		result = libfsext_attributes_block_read_header_data(
		          io_handle,
		          fsext_test_attributes_block_data1,
		          80,
		          &error );

		if( fsext_test_malloc_attempts_before_fail != -1 )
		{
			fsext_test_malloc_attempts_before_fail = -1;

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
	for( test_number = 0;
	     test_number < number_of_memset_fail_tests;
	     test_number++ )
	{
		/* Test libfsext_attributes_block_read_header_data with memset failing
		 */
		fsext_test_memset_attempts_before_fail = test_number;

		result = libfsext_attributes_block_read_header_data(
		          io_handle,
		          fsext_test_attributes_block_data1,
		          80,
		          &error );

		if( fsext_test_memset_attempts_before_fail != -1 )
		{
			fsext_test_memset_attempts_before_fail = -1;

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
	return( 0 );
}

/* Tests the libfsext_attributes_block_read_entries_data function
 * Returns 1 if successful or 0 if not
 */
int fsext_test_attributes_block_read_entries_data(
     void )
{
	libcdata_array_t *extended_attributes = NULL;
	libcerror_error_t *error              = NULL;
	int number_of_attributes              = 0;
	int result                            = 0;

#if defined( HAVE_FSEXT_TEST_MEMORY )
	int number_of_malloc_fail_tests       = 3;
	int number_of_memcpy_fail_tests       = 1;
	int number_of_memset_fail_tests       = 1;
	int test_number                       = 0;
#endif

	/* Setup
	 */
	result = libcdata_array_initialize(
	          &extended_attributes,
	          0,
	          NULL );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSEXT_TEST_ASSERT_IS_NOT_NULL(
	 "extended_attributes",
	 extended_attributes );

	/* Test regular cases
	 */
	result = libfsext_attributes_block_read_entries_data(
	          fsext_test_attributes_block_data1,
	          80,
	          32,
	          extended_attributes,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSEXT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libcdata_array_get_number_of_entries(
	          extended_attributes,
	          &number_of_attributes,
	          NULL );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "number of attributes",
	 number_of_attributes,
	 1 );

	FSEXT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libcdata_array_empty(
	          extended_attributes,
	          (int (*)(intptr_t **, libcerror_error_t **)) &libfsext_attribute_values_free,
	          NULL );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsext_attributes_block_read_entries_data(
	          fsext_test_attributes_block_data2,
	          80,
	          32,
	          extended_attributes,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSEXT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libcdata_array_get_number_of_entries(
	          extended_attributes,
	          &number_of_attributes,
	          NULL );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "number of attributes",
	 number_of_attributes,
	 1 );

	FSEXT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libcdata_array_empty(
	          extended_attributes,
	          (int (*)(intptr_t **, libcerror_error_t **)) &libfsext_attribute_values_free,
	          NULL );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test error cases
	 */
	result = libfsext_attributes_block_read_entries_data(
	          NULL,
	          80,
	          32,
	          extended_attributes,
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

	result = libfsext_attributes_block_read_entries_data(
	          fsext_test_attributes_block_data1,
	          17,
	          0,
	          extended_attributes,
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

	result = libfsext_attributes_block_read_entries_data(
	          fsext_test_attributes_block_data1,
	          (size_t) SSIZE_MAX + 1,
	          32,
	          extended_attributes,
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

	result = libfsext_attributes_block_read_entries_data(
	          fsext_test_attributes_block_data1,
	          80,
	          80,
	          extended_attributes,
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
		/* Test libfsext_attributes_block_read_entries_data with malloc failing
		 */
		fsext_test_malloc_attempts_before_fail = test_number;

		result = libfsext_attributes_block_read_entries_data(
		          fsext_test_attributes_block_data2,
		          80,
		          32,
		          extended_attributes,
		          &error );

		if( fsext_test_malloc_attempts_before_fail != -1 )
		{
			fsext_test_malloc_attempts_before_fail = -1;

			FSEXT_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			result = libcdata_array_empty(
			          extended_attributes,
			          (int (*)(intptr_t **, libcerror_error_t **)) &libfsext_attribute_values_free,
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
	for( test_number = 0;
	     test_number < number_of_memcpy_fail_tests;
	     test_number++ )
	{
		/* Test libfsext_attributes_block_read_entries_data with memcpy failing
		 */
		fsext_test_memcpy_attempts_before_fail = test_number;

		result = libfsext_attributes_block_read_entries_data(
		          fsext_test_attributes_block_data2,
		          80,
		          32,
		          extended_attributes,
		          &error );

		if( fsext_test_memcpy_attempts_before_fail != -1 )
		{
			fsext_test_memcpy_attempts_before_fail = -1;

			FSEXT_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			result = libcdata_array_empty(
			          extended_attributes,
			          (int (*)(intptr_t **, libcerror_error_t **)) &libfsext_attribute_values_free,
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
	for( test_number = 0;
	     test_number < number_of_memset_fail_tests;
	     test_number++ )
	{
		/* Test libfsext_attributes_block_read_entries_data with memset failing
		 */
		fsext_test_memset_attempts_before_fail = test_number;

		result = libfsext_attributes_block_read_entries_data(
		          fsext_test_attributes_block_data1,
		          80,
		          32,
		          extended_attributes,
		          &error );

		if( fsext_test_memset_attempts_before_fail != -1 )
		{
			fsext_test_memset_attempts_before_fail = -1;

			FSEXT_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			result = libcdata_array_empty(
			          extended_attributes,
			          (int (*)(intptr_t **, libcerror_error_t **)) &libfsext_attribute_values_free,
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
	result = libcdata_array_free(
	          &extended_attributes,
	          (int (*)(intptr_t **, libcerror_error_t **)) &libfsext_attribute_values_free,
	          NULL );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSEXT_TEST_ASSERT_IS_NULL(
	 "extended_attributes",
	 extended_attributes );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( extended_attributes != NULL )
	{
		libcdata_array_free(
		 &extended_attributes,
		 (int (*)(intptr_t **, libcerror_error_t **)) &libfsext_attribute_values_free,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfsext_attributes_block_read_file_io_handle function
 * Returns 1 if successful or 0 if not
 */
int fsext_test_attributes_block_read_file_io_handle(
     void )
{
	libcdata_array_t *extended_attributes = NULL;
	libcerror_error_t *error              = NULL;
	libbfio_handle_t *file_io_handle      = NULL;
	libfsext_io_handle_t *io_handle       = NULL;
	void *memcpy_result                   = NULL;
	void *memset_result                   = NULL;
	int number_of_attributes              = 0;
	int result                            = 0;

#if defined( HAVE_FSEXT_TEST_MEMORY )
	int number_of_malloc_fail_tests       = 3;
	int test_number                       = 0;
#endif

	/* Setup
	 */
	result = libcdata_array_initialize(
	          &extended_attributes,
	          0,
	          NULL );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSEXT_TEST_ASSERT_IS_NOT_NULL(
	 "extended_attributes",
	 extended_attributes );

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
	                 fsext_test_attributes_block_data3,
	                 0,
	                 sizeof( fsext_test_attributes_block_data3 ) );

	FSEXT_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	memcpy_result = memory_copy(
	                 fsext_test_attributes_block_data3,
	                 fsext_test_attributes_block_data1,
	                 80 );

	FSEXT_TEST_ASSERT_IS_NOT_NULL(
	 "memcpy_result",
	 memcpy_result );
	result = fsext_test_open_file_io_handle(
	          &file_io_handle,
	          fsext_test_attributes_block_data3,
	          sizeof( fsext_test_attributes_block_data3 ),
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
	result = libfsext_attributes_block_read_file_io_handle(
	          extended_attributes,
	          io_handle,
	          file_io_handle,
	          0,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSEXT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libcdata_array_get_number_of_entries(
	          extended_attributes,
	          &number_of_attributes,
	          NULL );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "number of attributes",
	 number_of_attributes,
	 1 );

	FSEXT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsext_attributes_block_read_file_io_handle(
	          extended_attributes,
	          io_handle,
	          file_io_handle,
	          0,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSEXT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libcdata_array_get_number_of_entries(
	          extended_attributes,
	          &number_of_attributes,
	          NULL );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "number of attributes",
	 number_of_attributes,
	 2 );

	FSEXT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfsext_attributes_block_read_file_io_handle(
	          NULL,
	          io_handle,
	          file_io_handle,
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

	result = libfsext_attributes_block_read_file_io_handle(
	          extended_attributes,
	          NULL,
	          file_io_handle,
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

	io_handle->block_size = 0;

	result = libfsext_attributes_block_read_file_io_handle(
	          extended_attributes,
	          io_handle,
	          file_io_handle,
	          0,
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

	result = libfsext_attributes_block_read_file_io_handle(
	          extended_attributes,
	          io_handle,
	          NULL,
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

	result = libfsext_attributes_block_read_file_io_handle(
	          extended_attributes,
	          io_handle,
	          file_io_handle,
	          4096,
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
		/* Test libfsext_attributes_block_read_file_io_handle with malloc failing
		 */
		fsext_test_malloc_attempts_before_fail = test_number;

		result = libfsext_attributes_block_read_file_io_handle(
		          extended_attributes,
		          io_handle,
		          file_io_handle,
		          0,
		          &error );

		if( fsext_test_malloc_attempts_before_fail != -1 )
		{
			fsext_test_malloc_attempts_before_fail = -1;

			FSEXT_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			result = libcdata_array_empty(
			          extended_attributes,
			          (int (*)(intptr_t **, libcerror_error_t **)) &libfsext_attribute_values_free,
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

	result = libcdata_array_free(
	          &extended_attributes,
	          (int (*)(intptr_t **, libcerror_error_t **)) &libfsext_attribute_values_free,
	          NULL );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSEXT_TEST_ASSERT_IS_NULL(
	 "extended_attributes",
	 extended_attributes );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( extended_attributes != NULL )
	{
		libcdata_array_free(
		 &extended_attributes,
		 (int (*)(intptr_t **, libcerror_error_t **)) &libfsext_attribute_values_free,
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
		fsext_test_close_file_io_handle(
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
	 "libfsext_attributes_block_read_header_data",
	 fsext_test_attributes_block_read_header_data );

	FSEXT_TEST_RUN(
	 "libfsext_attributes_block_read_entries_data",
	 fsext_test_attributes_block_read_entries_data );

	FSEXT_TEST_RUN(
	 "libfsext_attributes_block_read_file_io_handle",
	 fsext_test_attributes_block_read_file_io_handle );

#endif /* defined( __GNUC__ ) && !defined( LIBFSEXT_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBFSEXT_DLL_IMPORT )

on_error:
	return( EXIT_FAILURE );

#endif
}
