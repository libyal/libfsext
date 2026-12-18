/*
 * Library buffer_data_handle type test program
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

#include "fsext_test_libcerror.h"
#include "fsext_test_libfsext.h"
#include "fsext_test_macros.h"
#include "fsext_test_memory.h"
#include "fsext_test_unused.h"

#include "../libfsext/libfsext_buffer_data_handle.h"
#include "../libfsext/libfsext_definitions.h"

uint8_t fsext_test_buffer_data_handle_data1[ 16 ] = {
	0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0a, 0x0b, 0x0c, 0x0d, 0x0e, 0x0f };

#if defined( __GNUC__ ) && !defined( LIBFSEXT_DLL_IMPORT )

/* Tests the libfsext_buffer_data_handle_initialize function
 * Returns 1 if successful or 0 if not
 */
int fsext_test_buffer_data_handle_initialize(
     void )
{
	libcerror_error_t *error                   = NULL;
	libfsext_buffer_data_handle_t *data_handle = NULL;
	int result                                 = 0;

#if defined( HAVE_FSEXT_TEST_MEMORY )
	int number_of_malloc_fail_tests            = 1;
	int number_of_memset_fail_tests            = 1;
	int test_number                            = 0;
#endif

	/* Test regular cases
	 */
	result = libfsext_buffer_data_handle_initialize(
	          &data_handle,
	          16,
	          fsext_test_buffer_data_handle_data1,
	          16,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSEXT_TEST_ASSERT_IS_NOT_NULL(
	 "data_handle",
	 data_handle );

	FSEXT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsext_buffer_data_handle_free(
	          &data_handle,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSEXT_TEST_ASSERT_IS_NULL(
	 "data_handle",
	 data_handle );

	FSEXT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsext_buffer_data_handle_initialize(
	          &data_handle,
	          16,
	          NULL,
	          0,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSEXT_TEST_ASSERT_IS_NOT_NULL(
	 "data_handle",
	 data_handle );

	FSEXT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsext_buffer_data_handle_free(
	          &data_handle,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSEXT_TEST_ASSERT_IS_NULL(
	 "data_handle",
	 data_handle );

	FSEXT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfsext_buffer_data_handle_initialize(
	          NULL,
	          16,
	          fsext_test_buffer_data_handle_data1,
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

	data_handle = (libfsext_buffer_data_handle_t *) 0x12345678UL;

	result = libfsext_buffer_data_handle_initialize(
	          &data_handle,
	          16,
	          fsext_test_buffer_data_handle_data1,
	          16,
	          &error );

	data_handle = NULL;

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSEXT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsext_buffer_data_handle_initialize(
	          &data_handle,
	          16,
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

	result = libfsext_buffer_data_handle_initialize(
	          &data_handle,
	          16,
	          fsext_test_buffer_data_handle_data1,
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
		/* Test libfsext_buffer_data_handle_initialize with malloc failing
		 */
		fsext_test_malloc_attempts_before_fail = test_number;

		result = libfsext_buffer_data_handle_initialize(
		          &data_handle,
		          16,
		          fsext_test_buffer_data_handle_data1,
		          16,
		          &error );

		if( fsext_test_malloc_attempts_before_fail != -1 )
		{
			fsext_test_malloc_attempts_before_fail = -1;

			if( data_handle != NULL )
			{
				libfsext_buffer_data_handle_free(
				 &data_handle,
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
			 "data_handle",
			 data_handle );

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
		/* Test libfsext_buffer_data_handle_initialize with memset failing
		 */
		fsext_test_memset_attempts_before_fail = test_number;

		result = libfsext_buffer_data_handle_initialize(
		          &data_handle,
		          16,
		          fsext_test_buffer_data_handle_data1,
		          16,
		          &error );

		if( fsext_test_memset_attempts_before_fail != -1 )
		{
			fsext_test_memset_attempts_before_fail = -1;

			if( data_handle != NULL )
			{
				libfsext_buffer_data_handle_free(
				 &data_handle,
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
			 "data_handle",
			 data_handle );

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
	if( data_handle != NULL )
	{
		libfsext_buffer_data_handle_free(
		 &data_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfsext_buffer_data_handle_free function
 * Returns 1 if successful or 0 if not
 */
int fsext_test_buffer_data_handle_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libfsext_buffer_data_handle_free(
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

/* Tests the libfsext_buffer_data_handle_read_segment_data function
 * Returns 1 if successful or 0 if not
 */
int fsext_test_buffer_data_handle_read_segment_data(
     void )
{
	uint8_t buffer[ 32 ];

	libcerror_error_t *error                   = NULL;
	libfsext_buffer_data_handle_t *data_handle = NULL;
	ssize_t read_count                         = 0;
	int result                                 = 0;

	/* Initialize test
	 */
	result = libfsext_buffer_data_handle_initialize(
	          &data_handle,
	          24,
	          fsext_test_buffer_data_handle_data1,
	          16,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSEXT_TEST_ASSERT_IS_NOT_NULL(
	 "data_handle",
	 data_handle );

	FSEXT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	read_count = libfsext_buffer_data_handle_read_segment_data(
	              data_handle,
	              NULL,
	              0,
	              0,
	              buffer,
	              8,
	              0,
	              0,
	              &error );

	FSEXT_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 8 );

	FSEXT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          buffer,
	          fsext_test_buffer_data_handle_data1,
	          8 );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	read_count = libfsext_buffer_data_handle_read_segment_data(
	              data_handle,
	              NULL,
	              0,
	              0,
	              buffer,
	              16,
	              0,
	              0,
	              &error );

	FSEXT_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 8 );

	FSEXT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          buffer,
	          &( fsext_test_buffer_data_handle_data1[ 8 ] ),
	          8 );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test reading past end of data
	 */
	read_count = libfsext_buffer_data_handle_read_segment_data(
	              data_handle,
	              NULL,
	              0,
	              0,
	              buffer,
	              8,
	              0,
	              0,
	              &error );

	FSEXT_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 0 );

	FSEXT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test sparse segment read
	 */
	data_handle->current_offset = 0;

	read_count = libfsext_buffer_data_handle_read_segment_data(
	              data_handle,
	              NULL,
	              0,
	              0,
	              buffer,
	              8,
	              LIBFSEXT_EXTENT_FLAG_IS_SPARSE,
	              0,
	              &error );

	FSEXT_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 8 );

	FSEXT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	read_count = libfsext_buffer_data_handle_read_segment_data(
	              data_handle,
	              NULL,
	              0,
	              0,
	              buffer,
	              32,
	              LIBFSEXT_EXTENT_FLAG_IS_SPARSE,
	              0,
	              &error );

	FSEXT_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 16 );

	FSEXT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	read_count = libfsext_buffer_data_handle_read_segment_data(
	              data_handle,
	              NULL,
	              0,
	              0,
	              buffer,
	              8,
	              LIBFSEXT_EXTENT_FLAG_IS_SPARSE,
	              0,
	              &error );

	FSEXT_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 0 );

	FSEXT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	data_handle->current_offset = 0;

	read_count = libfsext_buffer_data_handle_read_segment_data(
	              NULL,
	              NULL,
	              0,
	              0,
	              buffer,
	              8,
	              0,
	              0,
	              &error );

	FSEXT_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	FSEXT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	data_handle->current_offset = -1;

	read_count = libfsext_buffer_data_handle_read_segment_data(
	              data_handle,
	              NULL,
	              0,
	              0,
	              buffer,
	              8,
	              0,
	              0,
	              &error );

	data_handle->current_offset = 0;

	FSEXT_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	FSEXT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	read_count = libfsext_buffer_data_handle_read_segment_data(
	              data_handle,
	              NULL,
	              2,
	              0,
	              buffer,
	              8,
	              0,
	              0,
	              &error );

	FSEXT_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	FSEXT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	read_count = libfsext_buffer_data_handle_read_segment_data(
	              data_handle,
	              NULL,
	              0,
	              0,
	              NULL,
	              8,
	              0,
	              0,
	              &error );

	FSEXT_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	FSEXT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	read_count = libfsext_buffer_data_handle_read_segment_data(
	              data_handle,
	              NULL,
	              0,
	              0,
	              buffer,
	              (size_t) SSIZE_MAX + 1,
	              0,
	              0,
	              &error );

	FSEXT_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	FSEXT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#if defined( HAVE_FSEXT_TEST_MEMORY ) && defined( OPTIMIZATION_DISABLED )

	/* Test libfsext_buffer_data_handle_read_segment_data with memset failing
	 */
	fsext_test_memset_attempts_before_fail = 0;

	read_count = libfsext_buffer_data_handle_read_segment_data(
	              data_handle,
	              NULL,
	              0,
	              0,
	              buffer,
	              8,
	              LIBFSEXT_EXTENT_FLAG_IS_SPARSE,
	              0,
	              &error );

	if( fsext_test_memset_attempts_before_fail != -1 )
	{
		fsext_test_memset_attempts_before_fail = -1;
	}
	else
	{
		FSEXT_TEST_ASSERT_EQUAL_SSIZE(
		 "read_count",
		 read_count,
		 (ssize_t) -1 );

		FSEXT_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
	/* Test libfsext_buffer_data_handle_read_segment_data with memcpy failing
	 */
	data_handle->current_offset            = 0;
	fsext_test_memcpy_attempts_before_fail = 0;

	read_count = libfsext_buffer_data_handle_read_segment_data(
	              data_handle,
	              NULL,
	              0,
	              0,
	              buffer,
	              8,
	              0,
	              0,
	              &error );

	if( fsext_test_memcpy_attempts_before_fail != -1 )
	{
		fsext_test_memcpy_attempts_before_fail = -1;
	}
	else
	{
		FSEXT_TEST_ASSERT_EQUAL_SSIZE(
		 "read_count",
		 read_count,
		 (ssize_t) -1 );

		FSEXT_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
#endif /* defined( HAVE_FSEXT_TEST_MEMORY ) && defined( OPTIMIZATION_DISABLED ) */

	/* Clean up
	 */
	result = libfsext_buffer_data_handle_free(
	          &data_handle,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSEXT_TEST_ASSERT_IS_NULL(
	 "data_handle",
	 data_handle );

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
	if( data_handle != NULL )
	{
		libfsext_buffer_data_handle_free(
		 &data_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfsext_buffer_data_handle_seek_segment_offset function
 * Returns 1 if successful or 0 if not
 */
int fsext_test_buffer_data_handle_seek_segment_offset(
     void )
{
	libcerror_error_t *error                   = NULL;
	libfsext_buffer_data_handle_t *data_handle = NULL;
	off64_t offset                             = 0;
	int result                                 = 0;

	/* Initialize test
	 */
	result = libfsext_buffer_data_handle_initialize(
	          &data_handle,
	          16,
	          fsext_test_buffer_data_handle_data1,
	          16,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSEXT_TEST_ASSERT_IS_NOT_NULL(
	 "data_handle",
	 data_handle );

	FSEXT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	offset = libfsext_buffer_data_handle_seek_segment_offset(
	          data_handle,
	          NULL,
	          0,
	          0,
	          8,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) 8 );

	FSEXT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	offset = libfsext_buffer_data_handle_seek_segment_offset(
	          NULL,
	          NULL,
	          0,
	          0,
	          0,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) -1 );

	FSEXT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	offset = libfsext_buffer_data_handle_seek_segment_offset(
	          data_handle,
	          NULL,
	          2,
	          0,
	          0,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) -1 );

	FSEXT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	offset = libfsext_buffer_data_handle_seek_segment_offset(
	          data_handle,
	          NULL,
	          0,
	          0,
	          -1,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) -1 );

	FSEXT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	result = libfsext_buffer_data_handle_free(
	          &data_handle,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSEXT_TEST_ASSERT_IS_NULL(
	 "data_handle",
	 data_handle );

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
	if( data_handle != NULL )
	{
		libfsext_buffer_data_handle_free(
		 &data_handle,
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
	 "libfsext_buffer_data_handle_initialize",
	 fsext_test_buffer_data_handle_initialize );

	FSEXT_TEST_RUN(
	 "libfsext_buffer_data_handle_free",
	 fsext_test_buffer_data_handle_free );

	FSEXT_TEST_RUN(
	 "libfsext_buffer_data_handle_read_segment_data",
	 fsext_test_buffer_data_handle_read_segment_data );

	FSEXT_TEST_RUN(
	 "libfsext_buffer_data_handle_seek_segment_offset",
	 fsext_test_buffer_data_handle_seek_segment_offset );

#endif /* defined( __GNUC__ ) && !defined( LIBFSEXT_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBFSEXT_DLL_IMPORT )

on_error:
	return( EXIT_FAILURE );

#endif
}
