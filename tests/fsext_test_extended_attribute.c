/*
 * Library extended_attribute type test program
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
#include "../libfsext/libfsext_extended_attribute.h"
#include "../libfsext/libfsext_group_descriptor.h"
#include "../libfsext/libfsext_inode_table.h"
#include "../libfsext/libfsext_io_handle.h"
#include "../libfsext/libfsext_libcdata.h"
#include "../libfsext/libfsext_superblock.h"

uint8_t fsext_test_extended_attribute_entry_data1[ 24 ] = {
	0x08, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x10, 0x00, 0x00, 0x00, 0x2b, 0xfe, 0x48, 0x83,
	0x6d, 0x79, 0x78, 0x61, 0x74, 0x74, 0x72, 0x31 };

uint8_t fsext_test_extended_attribute_value_data1[ 16 ] = {
	'0', '1', '2', '3', '4', '5', '6', '7', '8', '9', 'a', 'b', 'c', 'd', 'e', 'f' };

uint8_t fsext_test_extended_attribute_inode_data1[ 128 ] = {
	0xa4, 0x81, 0x00, 0x00, 0x10, 0x00, 0x00, 0x00, 0xb4, 0x69, 0x47, 0x55, 0xb4, 0x69, 0x47, 0x55,
	0xb4, 0x69, 0x47, 0x55, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x02, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x08, 0x00, 0x00, 0x00, 0x00, 0x00, 0x0a, 0xf3, 0x01, 0x00, 0x04, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };

#if defined( __GNUC__ ) && !defined( LIBFSEXT_DLL_IMPORT )

/* Tests the libfsext_extended_attribute_initialize function
 * Returns 1 if successful or 0 if not
 */
int fsext_test_extended_attribute_initialize(
     void )
{
	libcerror_error_t *error                        = NULL;
	libfsext_attribute_values_t *attribute_values   = NULL;
	libfsext_extended_attribute_t *extended_attr    = NULL;
	libfsext_io_handle_t *io_handle                 = NULL;
	int result                                      = 0;

#if defined( HAVE_FSEXT_TEST_MEMORY )
	int number_of_malloc_fail_tests                 = 1;
	int number_of_memset_fail_tests                 = 1;
	int test_number                                 = 0;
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

	result = libfsext_attribute_values_initialize(
	          &attribute_values,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test regular cases
	 */
	result = libfsext_extended_attribute_initialize(
	          &extended_attr,
	          io_handle,
	          NULL,
	          NULL,
	          attribute_values,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSEXT_TEST_ASSERT_IS_NOT_NULL(
	 "extended_attr",
	 extended_attr );

	FSEXT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsext_extended_attribute_free(
	          &extended_attr,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSEXT_TEST_ASSERT_IS_NULL(
	 "extended_attr",
	 extended_attr );

	FSEXT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfsext_extended_attribute_initialize(
	          NULL,
	          io_handle,
	          NULL,
	          NULL,
	          attribute_values,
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

	extended_attr = (libfsext_extended_attribute_t *) 0x12345678UL;

	result = libfsext_extended_attribute_initialize(
	          &extended_attr,
	          io_handle,
	          NULL,
	          NULL,
	          attribute_values,
	          &error );

	extended_attr = NULL;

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
		/* Test libfsext_extended_attribute_initialize with malloc failing
		 */
		fsext_test_malloc_attempts_before_fail = test_number;

		result = libfsext_extended_attribute_initialize(
		          &extended_attr,
		          io_handle,
		          NULL,
		          NULL,
		          attribute_values,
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

			FSEXT_TEST_ASSERT_IS_NULL(
			 "extended_attr",
			 extended_attr );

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
		/* Test libfsext_extended_attribute_initialize with memset failing
		 */
		fsext_test_memset_attempts_before_fail = test_number;

		result = libfsext_extended_attribute_initialize(
		          &extended_attr,
		          io_handle,
		          NULL,
		          NULL,
		          attribute_values,
		          &error );

		if( fsext_test_memset_attempts_before_fail != -1 )
		{
			fsext_test_memset_attempts_before_fail = -1;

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

			FSEXT_TEST_ASSERT_IS_NULL(
			 "extended_attr",
			 extended_attr );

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
	result = libfsext_attribute_values_free(
	          &attribute_values,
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
	if( extended_attr != NULL )
	{
		libfsext_extended_attribute_free(
		 &extended_attr,
		 NULL );
	}
	if( attribute_values != NULL )
	{
		libfsext_attribute_values_free(
		 &attribute_values,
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

/* Tests the libfsext_extended_attribute_get_utf8_name_size function
 * Returns 1 if successful or 0 if not
 */
int fsext_test_extended_attribute_get_utf8_name_size(
     libfsext_extended_attribute_t *extended_attribute )
{
	libcerror_error_t *error = NULL;
	size_t utf8_name_size    = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = libfsext_extended_attribute_get_utf8_name_size(
	          extended_attribute,
	          &utf8_name_size,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSEXT_TEST_ASSERT_EQUAL_SIZE(
	 "utf8_name_size",
	 utf8_name_size,
	 (size_t) 14 );

	FSEXT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfsext_extended_attribute_get_utf8_name_size(
	          NULL,
	          &utf8_name_size,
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

	result = libfsext_extended_attribute_get_utf8_name_size(
	          extended_attribute,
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

/* Tests the libfsext_extended_attribute_get_utf8_name function
 * Returns 1 if successful or 0 if not
 */
int fsext_test_extended_attribute_get_utf8_name(
     libfsext_extended_attribute_t *extended_attribute )
{
	uint8_t utf8_name[ 64 ];

	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = libfsext_extended_attribute_get_utf8_name(
	          extended_attribute,
	          utf8_name,
	          64,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSEXT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          utf8_name,
	          "user.myxattr1",
	          14 );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test error cases
	 */
	result = libfsext_extended_attribute_get_utf8_name(
	          NULL,
	          utf8_name,
	          64,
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

	result = libfsext_extended_attribute_get_utf8_name(
	          extended_attribute,
	          NULL,
	          64,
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

	result = libfsext_extended_attribute_get_utf8_name(
	          extended_attribute,
	          utf8_name,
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

/* Tests the libfsext_extended_attribute_get_utf16_name_size function
 * Returns 1 if successful or 0 if not
 */
int fsext_test_extended_attribute_get_utf16_name_size(
     libfsext_extended_attribute_t *extended_attribute )
{
	libcerror_error_t *error = NULL;
	size_t utf16_name_size   = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = libfsext_extended_attribute_get_utf16_name_size(
	          extended_attribute,
	          &utf16_name_size,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSEXT_TEST_ASSERT_EQUAL_SIZE(
	 "utf16_name_size",
	 utf16_name_size,
	 (size_t) 14 );

	FSEXT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfsext_extended_attribute_get_utf16_name_size(
	          NULL,
	          &utf16_name_size,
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

	result = libfsext_extended_attribute_get_utf16_name_size(
	          extended_attribute,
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

/* Tests the libfsext_extended_attribute_get_utf16_name function
 * Returns 1 if successful or 0 if not
 */
int fsext_test_extended_attribute_get_utf16_name(
     libfsext_extended_attribute_t *extended_attribute )
{
	uint16_t utf16_name[ 64 ];

	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = libfsext_extended_attribute_get_utf16_name(
	          extended_attribute,
	          utf16_name,
	          64,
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
	result = libfsext_extended_attribute_get_utf16_name(
	          NULL,
	          utf16_name,
	          64,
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

	result = libfsext_extended_attribute_get_utf16_name(
	          extended_attribute,
	          NULL,
	          64,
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

	result = libfsext_extended_attribute_get_utf16_name(
	          extended_attribute,
	          utf16_name,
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

/* Tests the libfsext_extended_attribute_read_buffer, seek, offset, size and extents functions
 * Returns 1 if successful or 0 if not
 */
int fsext_test_extended_attribute_data_stream(
     libfsext_extended_attribute_t *extended_attribute,
     int expected_number_of_extents )
{
	uint8_t buffer[ 32 ];

	libcerror_error_t *error = NULL;
	size64_t extent_size     = 0;
	size64_t size            = 0;
	off64_t extent_offset    = 0;
	off64_t offset           = 0;
	ssize_t read_count       = 0;
	uint32_t extent_flags    = 0;
	int number_of_extents    = 0;
	int result               = 0;

	/* Test get_size
	 */
	result = libfsext_extended_attribute_get_size(
	          extended_attribute,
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

	FSEXT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsext_extended_attribute_get_size(
	          NULL,
	          &size,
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

	result = libfsext_extended_attribute_get_size(
	          extended_attribute,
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

	/* Test get_offset
	 */
	result = libfsext_extended_attribute_get_offset(
	          extended_attribute,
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

	FSEXT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsext_extended_attribute_get_offset(
	          NULL,
	          &offset,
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

	result = libfsext_extended_attribute_get_offset(
	          extended_attribute,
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

	/* Test read_buffer
	 */
	read_count = libfsext_extended_attribute_read_buffer(
	              extended_attribute,
	              buffer,
	              8,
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
	          fsext_test_extended_attribute_value_data1,
	          8 );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	read_count = libfsext_extended_attribute_read_buffer(
	              NULL,
	              buffer,
	              8,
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

	read_count = libfsext_extended_attribute_read_buffer(
	              extended_attribute,
	              NULL,
	              8,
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

	/* Test read_buffer_at_offset
	 */
	read_count = libfsext_extended_attribute_read_buffer_at_offset(
	              extended_attribute,
	              buffer,
	              8,
	              8,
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
	          &( fsext_test_extended_attribute_value_data1[ 8 ] ),
	          8 );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	read_count = libfsext_extended_attribute_read_buffer_at_offset(
	              NULL,
	              buffer,
	              8,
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

	read_count = libfsext_extended_attribute_read_buffer_at_offset(
	              extended_attribute,
	              buffer,
	              8,
	              -1,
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

	/* Test seek_offset
	 */
	offset = libfsext_extended_attribute_seek_offset(
	          extended_attribute,
	          4,
	          SEEK_SET,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) 4 );

	FSEXT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	offset = libfsext_extended_attribute_seek_offset(
	          NULL,
	          0,
	          SEEK_SET,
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

	offset = libfsext_extended_attribute_seek_offset(
	          extended_attribute,
	          -1,
	          SEEK_SET,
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

	/* Test extents
	 */
	result = libfsext_extended_attribute_get_number_of_extents(
	          extended_attribute,
	          &number_of_extents,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "number_of_extents",
	 number_of_extents,
	 expected_number_of_extents );

	FSEXT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsext_extended_attribute_get_number_of_extents(
	          NULL,
	          &number_of_extents,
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

	result = libfsext_extended_attribute_get_number_of_extents(
	          extended_attribute,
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

	if( expected_number_of_extents > 0 )
	{
		result = libfsext_extended_attribute_get_extent_by_index(
		          extended_attribute,
		          0,
		          &extent_offset,
		          &extent_size,
		          &extent_flags,
		          &error );

		FSEXT_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		FSEXT_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	result = libfsext_extended_attribute_get_extent_by_index(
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

	FSEXT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsext_extended_attribute_get_extent_by_index(
	          extended_attribute,
	          -1,
	          &extent_offset,
	          &extent_size,
	          &extent_flags,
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

	/* Test libfsext_internal_extended_attribute_get_data_stream error cases
	 */
	result = libfsext_internal_extended_attribute_get_data_stream(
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

	result = libfsext_internal_extended_attribute_get_data_stream(
	          (libfsext_internal_extended_attribute_t *) extended_attribute,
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

/* Tests inline and inode-backed extended attributes
 * Returns 1 if successful or 0 if not
 */
int fsext_test_extended_attribute_values_modes(
     void )
{
	uint8_t image_data[ 4096 ];

	libbfio_handle_t *file_io_handle              = NULL;
	libcdata_array_t *group_descriptors_array     = NULL;
	libcerror_error_t *error                      = NULL;
	libfsext_attribute_values_t *attribute_values = NULL;
	libfsext_extended_attribute_t *extended_attr  = NULL;
	libfsext_group_descriptor_t *group_descriptor = NULL;
	libfsext_inode_table_t *inode_table           = NULL;
	libfsext_io_handle_t *io_handle               = NULL;
	libfsext_superblock_t *superblock             = NULL;
	void *memcpy_result                           = NULL;
	void *memset_result                           = NULL;
	int entry_index                               = 0;
	int result                                    = 0;

#if defined( HAVE_FSEXT_TEST_MEMORY )
	int test_number                               = 0;
#endif

	/* Initialize inline extended attribute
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

	result = libfsext_attribute_values_initialize(
	          &attribute_values,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsext_attribute_values_read_data(
	          attribute_values,
	          fsext_test_extended_attribute_entry_data1,
	          24,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	attribute_values->value_data = (uint8_t *) memory_allocate(
	                                            16 );

	FSEXT_TEST_ASSERT_IS_NOT_NULL(
	 "attribute_values->value_data",
	 attribute_values->value_data );

	memcpy_result = memory_copy(
	                 attribute_values->value_data,
	                 fsext_test_extended_attribute_value_data1,
	                 16 );

	FSEXT_TEST_ASSERT_IS_NOT_NULL(
	 "memcpy_result",
	 memcpy_result );

	result = libfsext_extended_attribute_initialize(
	          &extended_attr,
	          io_handle,
	          NULL,
	          NULL,
	          attribute_values,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = fsext_test_extended_attribute_get_utf8_name_size(
	          extended_attr );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = fsext_test_extended_attribute_get_utf8_name(
	          extended_attr );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = fsext_test_extended_attribute_get_utf16_name_size(
	          extended_attr );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = fsext_test_extended_attribute_get_utf16_name(
	          extended_attr );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = fsext_test_extended_attribute_data_stream(
	          extended_attr,
	          0 );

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

	/* Test inode-backed extended attribute (EA inode #2 pointing to block 2)
	 */
	memset_result = memory_set(
	                 image_data,
	                 0,
	                 4096 );

	FSEXT_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	memcpy_result = memory_copy(
	                 &( image_data[ 1024 + 128 ] ),
	                 fsext_test_extended_attribute_inode_data1,
	                 128 );

	FSEXT_TEST_ASSERT_IS_NOT_NULL(
	 "memcpy_result",
	 memcpy_result );

	memcpy_result = memory_copy(
	                 &( image_data[ 2048 ] ),
	                 fsext_test_extended_attribute_value_data1,
	                 16 );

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

	attribute_values->value_data_inode_number = 2;

	result = libfsext_extended_attribute_initialize(
	          &extended_attr,
	          io_handle,
	          file_io_handle,
	          inode_table,
	          attribute_values,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = fsext_test_extended_attribute_data_stream(
	          extended_attr,
	          1 );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

#if defined( HAVE_FSEXT_TEST_MEMORY )
	/* Test malloc failures when creating inode-backed data stream
	 */
	for( test_number = 0;
	     test_number < 6;
	     test_number++ )
	{
		result = libfsext_extended_attribute_free(
		          &extended_attr,
		          &error );

		FSEXT_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libfsext_extended_attribute_initialize(
		          &extended_attr,
		          io_handle,
		          file_io_handle,
		          inode_table,
		          attribute_values,
		          &error );

		FSEXT_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		fsext_test_malloc_attempts_before_fail = test_number;

		result = libfsext_internal_extended_attribute_get_data_stream(
		          (libfsext_internal_extended_attribute_t *) extended_attr,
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
	result = libfsext_extended_attribute_free(
	          &extended_attr,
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

	result = fsext_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libfsext_attribute_values_free(
	          &attribute_values,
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
	if( extended_attr != NULL )
	{
		libfsext_extended_attribute_free(
		 &extended_attr,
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
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	if( attribute_values != NULL )
	{
		libfsext_attribute_values_free(
		 &attribute_values,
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

/* Tests the libfsext_extended_attribute_free function
 * Returns 1 if successful or 0 if not
 */
int fsext_test_extended_attribute_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libfsext_extended_attribute_free(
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
	 "libfsext_extended_attribute_initialize",
	 fsext_test_extended_attribute_initialize );

#endif

	FSEXT_TEST_RUN(
	 "libfsext_extended_attribute_free",
	 fsext_test_extended_attribute_free );

#if defined( __GNUC__ ) && !defined( LIBFSEXT_DLL_IMPORT )

	FSEXT_TEST_RUN(
	 "libfsext_extended_attribute_values_modes",
	 fsext_test_extended_attribute_values_modes );

#endif

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
