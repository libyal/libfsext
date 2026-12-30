/*
 * Tools info_handle type test program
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
#include <narrow_string.h>
#include <system_string.h>
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "fsext_test_libcerror.h"
#include "fsext_test_libfsext.h"
#include "fsext_test_macros.h"
#include "fsext_test_memory.h"
#include "fsext_test_tools_image.h"
#include "fsext_test_unused.h"

#include "../fsexttools/info_handle.h"

/* Tests the info_handle_system_string_copy_from_64_bit_in_decimal function
 * Returns 1 if successful or 0 if not
 */
int fsext_test_tools_info_handle_copy_from_64_bit_in_decimal(
     void )
{
	libcerror_error_t *error = NULL;
	uint64_t value_64bit     = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = info_handle_system_string_copy_from_64_bit_in_decimal(
	          _SYSTEM_STRING( "2048" ),
	          5,
	          &value_64bit,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSEXT_TEST_ASSERT_EQUAL_UINT64(
	 "value_64bit",
	 value_64bit,
	 (uint64_t) 2048 );

	result = info_handle_system_string_copy_from_64_bit_in_decimal(
	          _SYSTEM_STRING( "+12" ),
	          4,
	          &value_64bit,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSEXT_TEST_ASSERT_EQUAL_UINT64(
	 "value_64bit",
	 value_64bit,
	 (uint64_t) 12 );

	result = info_handle_system_string_copy_from_64_bit_in_decimal(
	          _SYSTEM_STRING( "-7" ),
	          3,
	          &value_64bit,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSEXT_TEST_ASSERT_EQUAL_INT64(
	 "value_64bit",
	 (int64_t) value_64bit,
	 (int64_t) -7 );

	/* Test error cases
	 */
	result = info_handle_system_string_copy_from_64_bit_in_decimal(
	          NULL,
	          5,
	          &value_64bit,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_system_string_copy_from_64_bit_in_decimal(
	          _SYSTEM_STRING( "2048" ),
	          (size_t) SSIZE_MAX + 1,
	          &value_64bit,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_system_string_copy_from_64_bit_in_decimal(
	          _SYSTEM_STRING( "2048" ),
	          5,
	          NULL,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_system_string_copy_from_64_bit_in_decimal(
	          _SYSTEM_STRING( "1234567890123456789012345" ),
	          26,
	          &value_64bit,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_system_string_copy_from_64_bit_in_decimal(
	          _SYSTEM_STRING( "20x8" ),
	          5,
	          &value_64bit,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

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

/* Tests the info_handle_initialize and info_handle_free functions
 * Returns 1 if successful or 0 if not
 */
int fsext_test_tools_info_handle_initialize(
     void )
{
	info_handle_t *info_handle      = NULL;
	libcerror_error_t *error        = NULL;
	int result                      = 0;

#if defined( HAVE_FSEXT_TEST_MEMORY )
	int number_of_malloc_fail_tests = 6;
	int number_of_memset_fail_tests = 1;
	int test_number                 = 0;
#endif

	/* Test regular cases
	 */
	result = info_handle_initialize(
	          &info_handle,
	          0,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSEXT_TEST_ASSERT_IS_NOT_NULL(
	 "info_handle",
	 info_handle );

	FSEXT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = info_handle_free(
	          &info_handle,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSEXT_TEST_ASSERT_IS_NULL(
	 "info_handle",
	 info_handle );

	FSEXT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = info_handle_initialize(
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

	info_handle = (info_handle_t *) 0x12345678UL;

	result = info_handle_initialize(
	          &info_handle,
	          0,
	          &error );

	info_handle = NULL;

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSEXT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = info_handle_free(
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
		fsext_test_malloc_attempts_before_fail = test_number;

		result = info_handle_initialize(
		          &info_handle,
		          0,
		          &error );

		if( fsext_test_malloc_attempts_before_fail != -1 )
		{
			fsext_test_malloc_attempts_before_fail = -1;

			if( info_handle != NULL )
			{
				info_handle_free(
				 &info_handle,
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
			 "info_handle",
			 info_handle );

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

		result = info_handle_initialize(
		          &info_handle,
		          0,
		          &error );

		if( fsext_test_memset_attempts_before_fail != -1 )
		{
			fsext_test_memset_attempts_before_fail = -1;

			if( info_handle != NULL )
			{
				info_handle_free(
				 &info_handle,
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
			 "info_handle",
			 info_handle );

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
	if( info_handle != NULL )
	{
		info_handle_free(
		 &info_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests helper formatting functions of info_handle
 * Returns 1 if successful or 0 if not
 */
int fsext_test_tools_info_handle_formatters(
     void )
{
	system_character_t control_string[ 5 ] = { 'a', 0x03, 0x7f, 'b', 0 };
	system_character_t invalid_utf8[ 4 ]   = { 'a', (system_character_t) 0xed, (system_character_t) 0xa0, (system_character_t) 0x80 };

	FILE *notify_stream        = NULL;
	info_handle_t *info_handle = NULL;
	libcerror_error_t *error   = NULL;
	int has_notify_file        = 0;
	int result                 = 0;

#if defined( HAVE_FSEXT_TEST_MEMORY )
	int test_number            = 0;
#endif

	result = info_handle_initialize(
	          &info_handle,
	          0,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	notify_stream = file_stream_open(
	                 "fsext_test_info_notify.tmp",
	                 FILE_STREAM_OPEN_WRITE );

	FSEXT_TEST_ASSERT_IS_NOT_NULL(
	 "notify_stream",
	 notify_stream );

	has_notify_file            = 1;
	info_handle->notify_stream = notify_stream;

	/* Test feature flags printers with all bits set
	 */
	info_handle_compatible_features_flags_fprint(
	 0xffffffffUL,
	 notify_stream );

	info_handle_incompatible_features_flags_fprint(
	 0xffffffffUL,
	 notify_stream );

	info_handle_read_only_compatible_features_flags_fprint(
	 0xffffffffUL,
	 notify_stream );

	/* Test name_value_fprint (regular, control chars, invalid UTF-8, errors, malloc fail)
	 */
	result = info_handle_name_value_fprint(
	          NULL,
	          _SYSTEM_STRING( "test" ),
	          4,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_name_value_fprint(
	          info_handle,
	          NULL,
	          4,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_name_value_fprint(
	          info_handle,
	          _SYSTEM_STRING( "test" ),
	          (size_t) SSIZE_MAX,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_name_value_fprint(
	          info_handle,
	          _SYSTEM_STRING( "test" ),
	          4,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_name_value_fprint(
	          info_handle,
	          control_string,
	          4,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_name_value_fprint(
	          info_handle,
	          invalid_utf8,
	          4,
	          &error );

	if( result == -1 )
	{
		FSEXT_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
#if defined( HAVE_FSEXT_TEST_MEMORY )
	fsext_test_malloc_attempts_before_fail = 0;

	result = info_handle_name_value_fprint(
	          info_handle,
	          _SYSTEM_STRING( "test" ),
	          4,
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
#endif /* defined( HAVE_FSEXT_TEST_MEMORY ) */

#if !defined( HAVE_WIDE_SYSTEM_CHARACTER )
	result = info_handle_name_value_fprint(
	          info_handle,
	          "\xff\xff",
	          2,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );
#endif /* !defined( HAVE_WIDE_SYSTEM_CHARACTER ) */

	/* Test POSIX time printers (seconds & nanoseconds: NULL, 0, non-zero, malloc fail)
	 */
	result = info_handle_posix_time_in_seconds_value_fprint(
	          NULL,
	          "Time",
	          0,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_posix_time_in_seconds_value_fprint(
	          info_handle,
	          "Time",
	          0,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_posix_time_in_seconds_value_fprint(
	          info_handle,
	          "Time",
	          1700000000,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_posix_time_in_nano_seconds_value_fprint(
	          NULL,
	          "Time",
	          0,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_posix_time_in_nano_seconds_value_fprint(
	          info_handle,
	          "Time",
	          0,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_posix_time_in_nano_seconds_value_fprint(
	          info_handle,
	          "Time",
	          (int64_t) 1700000000 * 1000000000,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

#if defined( HAVE_FSEXT_TEST_MEMORY )
	for( test_number = 0;
	     test_number < 4;
	     test_number++ )
	{
		fsext_test_malloc_attempts_before_fail = test_number;

		result = info_handle_posix_time_in_seconds_value_fprint(
		          info_handle,
		          "Time",
		          1700000000,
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
		fsext_test_malloc_attempts_before_fail = test_number;

		result = info_handle_posix_time_in_nano_seconds_value_fprint(
		          info_handle,
		          "Time",
		          (int64_t) 1700000000 * 1000000000,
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
	}
#endif /* defined( HAVE_FSEXT_TEST_MEMORY ) */

	result = file_stream_close(
	          notify_stream );

	notify_stream = NULL;

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = info_handle_free(
	          &info_handle,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	remove(
	 "fsext_test_info_notify.tmp" );

	has_notify_file = 0;

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( notify_stream != NULL )
	{
		file_stream_close(
		 notify_stream );
	}
	if( info_handle != NULL )
	{
		info_handle_free(
		 &info_handle,
		 NULL );
	}
	if( has_notify_file != 0 )
	{
		remove(
		 "fsext_test_info_notify.tmp" );
	}
	return( 0 );
}

/* Tests info_handle operations on a synthetic ext4 image file
 * Returns 1 if successful or 0 if not
 */
int fsext_test_tools_info_handle_operations(
     void )
{
	char md5_string[ 33 ];

	FILE *notify_stream               = NULL;
	info_handle_t *info_handle        = NULL;
	libcerror_error_t *error          = NULL;
	libfsext_file_entry_t *file_entry = NULL;
	int has_bodyfile                  = 0;
	int has_image_file                = 0;
	int has_notify_file               = 0;
	int result                        = 0;

#if defined( HAVE_FSEXT_TEST_MEMORY )
	int test_number                   = 0;
#endif

	result = fsext_test_tools_write_ext4_image_file(
	          "fsext_test_info_image.tmp" );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	has_image_file = 1;

	notify_stream = file_stream_open(
	                 "fsext_test_info_ops.tmp",
	                 FILE_STREAM_OPEN_WRITE );

	FSEXT_TEST_ASSERT_IS_NOT_NULL(
	 "notify_stream",
	 notify_stream );

	has_notify_file = 1;

	result = info_handle_initialize(
	          &info_handle,
	          1,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	info_handle->notify_stream = notify_stream;

	/* Test signal_abort, set_volume_offset, set_bodyfile, open/close error cases
	 */
	result = info_handle_signal_abort(
	          NULL,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_signal_abort(
	          info_handle,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	info_handle->abort = 0;

	result = info_handle_set_volume_offset(
	          NULL,
	          _SYSTEM_STRING( "0" ),
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_set_volume_offset(
	          info_handle,
	          _SYSTEM_STRING( "bad" ),
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_set_volume_offset(
	          info_handle,
	          _SYSTEM_STRING( "0" ),
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_set_bodyfile(
	          NULL,
	          _SYSTEM_STRING( "fsext_test_info_body.tmp" ),
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_set_bodyfile(
	          info_handle,
	          NULL,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_set_bodyfile(
	          info_handle,
	          _SYSTEM_STRING( "/nonexistent_dir_xyz/bodyfile" ),
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_open_input(
	          NULL,
	          _SYSTEM_STRING( "fsext_test_info_image.tmp" ),
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_open_input(
	          info_handle,
	          _SYSTEM_STRING( "fsext_test_info_nonexistent.tmp" ),
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_close_input(
	          NULL,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_close_input(
	          info_handle,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test NULL-handle fprint error cases
	 */
	result = info_handle_file_entry_calculate_md5(
	          NULL,
	          NULL,
	          md5_string,
	          33,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_file_entry_value_with_name_fprint(
	          NULL,
	          NULL,
	          NULL,
	          0,
	          NULL,
	          0,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_file_system_hierarchy_fprint_file_entry(
	          NULL,
	          NULL,
	          _SYSTEM_STRING( "/" ),
	          1,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_file_system_hierarchy_fprint_file_entry(
	          info_handle,
	          NULL,
	          NULL,
	          1,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_file_system_hierarchy_fprint_file_entry(
	          info_handle,
	          NULL,
	          _SYSTEM_STRING( "/" ),
	          (size_t) SSIZE_MAX,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_file_entry_fprint_by_identifier(
	          NULL,
	          2,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_file_entry_fprint_by_path(
	          NULL,
	          _SYSTEM_STRING( "/" ),
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_file_system_hierarchy_fprint(
	          NULL,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_volume_fprint(
	          NULL,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test unopened volume error paths
	 */
	result = info_handle_volume_fprint(
	          info_handle,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_file_entries_fprint(
	          info_handle,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_file_system_hierarchy_fprint(
	          info_handle,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_file_entry_fprint_by_path(
	          info_handle,
	          _SYSTEM_STRING( "/file1" ),
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Open synthetic ext4 image and exercise all print modes
	 */
	result = info_handle_open_input(
	          info_handle,
	          _SYSTEM_STRING( "fsext_test_info_image.tmp" ),
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_signal_abort(
	          info_handle,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	info_handle->abort = 0;

	/* Test volume_fprint
	 */
	result = info_handle_volume_fprint(
	          info_handle,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test file_entries_fprint (all inodes: dir, files with/without crtime, empty, dev, blk, fifo, sock, symlink, inline+external xattrs)
	 */
	result = info_handle_file_entries_fprint(
	          info_handle,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test file_system_hierarchy_fprint (notify stream mode)
	 */
	result = info_handle_file_system_hierarchy_fprint(
	          info_handle,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test file_entry_fprint_by_identifier with invalid inode (returns 0)
	 */
	result = info_handle_file_entry_fprint_by_identifier(
	          info_handle,
	          9999,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test file_entry_fprint_by_path (valid & missing)
	 */
	result = info_handle_file_entry_fprint_by_path(
	          info_handle,
	          _SYSTEM_STRING( "/file1" ),
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_file_entry_fprint_by_path(
	          info_handle,
	          _SYSTEM_STRING( "/link1" ),
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_file_entry_fprint_by_path(
	          info_handle,
	          _SYSTEM_STRING( "/dev1" ),
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_file_entry_fprint_by_path(
	          info_handle,
	          _SYSTEM_STRING( "/ext2f" ),
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_file_entry_fprint_by_path(
	          info_handle,
	          _SYSTEM_STRING( "/missing" ),
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test file_entry_value_with_name_fprint directly with name and path
	 */
	result = libfsext_volume_get_file_entry_by_inode(
	          info_handle->input_volume,
	          12,
	          &file_entry,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_file_entry_value_with_name_fprint(
	          info_handle,
	          file_entry,
	          _SYSTEM_STRING( "/" ),
	          1,
	          _SYSTEM_STRING( "file1" ),
	          5,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test calculate_md5 (valid + too-small buffer + NULL file_entry)
	 */
	result = info_handle_file_entry_calculate_md5(
	          info_handle,
	          file_entry,
	          md5_string,
	          33,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_file_entry_calculate_md5(
	          info_handle,
	          file_entry,
	          md5_string,
	          4,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_file_entry_calculate_md5(
	          info_handle,
	          NULL,
	          md5_string,
	          33,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsext_file_entry_free(
	          &file_entry,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

#if defined( HAVE_FSEXT_TEST_MEMORY )
	/* Test malloc failures in notify mode (volume, file_entry by id/path, md5, hierarchy)
	 */
	for( test_number = 0;
	     test_number < 24;
	     test_number++ )
	{
		fsext_test_malloc_attempts_before_fail = test_number;

		result = info_handle_volume_fprint(
		          info_handle,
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
	}
	for( test_number = 0;
	     test_number < 24;
	     test_number++ )
	{
		fsext_test_malloc_attempts_before_fail = test_number;

		result = info_handle_file_entry_fprint_by_identifier(
		          info_handle,
		          12,
		          &error );

		if( fsext_test_malloc_attempts_before_fail != -1 )
		{
			fsext_test_malloc_attempts_before_fail = -1;
		}
		else
		{
			if( result == -1 )
			{
				libcerror_error_free(
				 &error );
			}
		}
		fsext_test_malloc_attempts_before_fail = test_number;

		result = info_handle_file_entry_fprint_by_path(
		          info_handle,
		          _SYSTEM_STRING( "/file1" ),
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
		fsext_test_malloc_attempts_before_fail = test_number;

		result = info_handle_file_entry_fprint_by_path(
		          info_handle,
		          _SYSTEM_STRING( "/link1" ),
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
	}
	result = libfsext_volume_get_file_entry_by_inode(
	          info_handle->input_volume,
	          2,
	          &file_entry,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_file_entry_calculate_md5(
	          info_handle,
	          file_entry,
	          md5_string,
	          33,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsext_file_entry_free(
	          &file_entry,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsext_volume_get_file_entry_by_inode(
	          info_handle->input_volume,
	          14,
	          &file_entry,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	for( test_number = 0;
	     test_number < 20;
	     test_number++ )
	{
		fsext_test_malloc_attempts_before_fail = test_number;

		result = info_handle_file_entry_value_with_name_fprint(
		          info_handle,
		          file_entry,
		          _SYSTEM_STRING( "/" ),
		          1,
		          _SYSTEM_STRING( "link1" ),
		          5,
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
	}
	result = libfsext_file_entry_free(
	          &file_entry,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsext_volume_get_file_entry_by_inode(
	          info_handle->input_volume,
	          12,
	          &file_entry,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Warm up cached xattrs on file_entry so malloc-fail hits xattr name allocation
	 */
	result = info_handle_file_entry_value_with_name_fprint(
	          info_handle,
	          file_entry,
	          _SYSTEM_STRING( "/" ),
	          1,
	          _SYSTEM_STRING( "file1" ),
	          5,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	for( test_number = 0;
	     test_number < 20;
	     test_number++ )
	{
		fsext_test_malloc_attempts_before_fail = test_number;

		result = info_handle_file_entry_calculate_md5(
		          info_handle,
		          file_entry,
		          md5_string,
		          33,
		          &error );

		if( fsext_test_malloc_attempts_before_fail != -1 )
		{
			fsext_test_malloc_attempts_before_fail = -1;
		}
		else
		{
			if( result == -1 )
			{
				libcerror_error_free(
				 &error );
			}
		}
		fsext_test_malloc_attempts_before_fail = test_number;

		result = info_handle_file_entry_value_with_name_fprint(
		          info_handle,
		          file_entry,
		          _SYSTEM_STRING( "/" ),
		          1,
		          _SYSTEM_STRING( "file1" ),
		          5,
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
	}
	result = libfsext_file_entry_free(
	          &file_entry,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test hierarchy_fprint_file_entry directly on dir1 (with name & sub-entry)
	 */
	result = info_handle_file_system_hierarchy_fprint_file_entry(
	          info_handle,
	          NULL,
	          _SYSTEM_STRING( "/" ),
	          1,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsext_volume_get_file_entry_by_utf8_path(
	          info_handle->input_volume,
	          (uint8_t *) "/dir1",
	          5,
	          &file_entry,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

#if !defined( HAVE_WIDE_SYSTEM_CHARACTER )
	result = info_handle_file_system_hierarchy_fprint_file_entry(
	          info_handle,
	          file_entry,
	          "\xff\xff",
	          2,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );
#endif /* !defined( HAVE_WIDE_SYSTEM_CHARACTER ) */

	for( test_number = 0;
	     test_number < 12;
	     test_number++ )
	{
		fsext_test_malloc_attempts_before_fail = test_number;

		result = info_handle_file_system_hierarchy_fprint_file_entry(
		          info_handle,
		          file_entry,
		          _SYSTEM_STRING( "/" ),
		          1,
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
	}
	for( test_number = 0;
	     test_number < 4;
	     test_number++ )
	{
		fsext_test_memcpy_attempts_before_fail = test_number;

		result = info_handle_file_system_hierarchy_fprint_file_entry(
		          info_handle,
		          file_entry,
		          _SYSTEM_STRING( "/" ),
		          1,
		          &error );

		if( fsext_test_memcpy_attempts_before_fail != -1 )
		{
			fsext_test_memcpy_attempts_before_fail = -1;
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
	result = libfsext_file_entry_free(
	          &file_entry,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	for( test_number = 0;
	     test_number < 40;
	     test_number++ )
	{
		fsext_test_malloc_attempts_before_fail = test_number;

		result = info_handle_file_system_hierarchy_fprint(
		          info_handle,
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
	}
	for( test_number = 0;
	     test_number < 8;
	     test_number++ )
	{
		fsext_test_malloc_attempts_before_fail = test_number;

		result = info_handle_file_entries_fprint(
		          info_handle,
		          &error );

		if( fsext_test_malloc_attempts_before_fail != -1 )
		{
			fsext_test_malloc_attempts_before_fail = -1;
		}
		else
		{
			if( result == -1 )
			{
				libcerror_error_free(
				 &error );
			}
		}
	}
	for( test_number = 0;
	     test_number < 3;
	     test_number++ )
	{
		fsext_test_memcpy_attempts_before_fail = test_number;

		result = info_handle_file_system_hierarchy_fprint(
		          info_handle,
		          &error );

		if( fsext_test_memcpy_attempts_before_fail != -1 )
		{
			fsext_test_memcpy_attempts_before_fail = -1;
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
#endif /* defined( HAVE_FSEXT_TEST_MEMORY ) */

	/* Test bodyfile mode (with MD5 = 1 and MD5 = 0) and duplicate set_bodyfile error
	 */
	result = info_handle_set_bodyfile(
	          info_handle,
	          _SYSTEM_STRING( "fsext_test_info_body.tmp" ),
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	has_bodyfile = 1;

	result = info_handle_set_bodyfile(
	          info_handle,
	          _SYSTEM_STRING( "fsext_test_info_body.tmp" ),
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_file_system_hierarchy_fprint(
	          info_handle,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

#if defined( HAVE_FSEXT_TEST_MEMORY )
	for( test_number = 0;
	     test_number < 16;
	     test_number++ )
	{
		fsext_test_malloc_attempts_before_fail = test_number;

		result = info_handle_file_system_hierarchy_fprint(
		          info_handle,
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
	}
#endif /* defined( HAVE_FSEXT_TEST_MEMORY ) */

	info_handle->calculate_md5 = 0;

	result = info_handle_file_system_hierarchy_fprint(
	          info_handle,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Close and free (also covers input_volume != NULL in info_handle_free)
	 */
	result = info_handle_close_input(
	          info_handle,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = info_handle_free(
	          &info_handle,
	          &error );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

#if defined( HAVE_FSEXT_TEST_MEMORY )
	for( test_number = 0;
	     test_number < 12;
	     test_number++ )
	{
		result = info_handle_initialize(
		          &info_handle,
		          0,
		          &error );

		FSEXT_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		fsext_test_malloc_attempts_before_fail = test_number;

		result = info_handle_open_input(
		          info_handle,
		          _SYSTEM_STRING( "fsext_test_info_image.tmp" ),
		          &error );

		if( fsext_test_malloc_attempts_before_fail != -1 )
		{
			fsext_test_malloc_attempts_before_fail = -1;

			if( result == 1 )
			{
				info_handle_close_input(
				 info_handle,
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
		result = info_handle_free(
		          &info_handle,
		          &error );

		FSEXT_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );
	}
#endif /* defined( HAVE_FSEXT_TEST_MEMORY ) */

	result = file_stream_close(
	          notify_stream );

	notify_stream = NULL;

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	remove(
	 "fsext_test_info_body.tmp" );

	has_bodyfile = 0;

	remove(
	 "fsext_test_info_ops.tmp" );

	has_notify_file = 0;

	remove(
	 "fsext_test_info_image.tmp" );

	has_image_file = 0;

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
	if( info_handle != NULL )
	{
		info_handle_free(
		 &info_handle,
		 NULL );
	}
	if( notify_stream != NULL )
	{
		file_stream_close(
		 notify_stream );
	}
	if( has_bodyfile != 0 )
	{
		remove(
		 "fsext_test_info_body.tmp" );
	}
	if( has_notify_file != 0 )
	{
		remove(
		 "fsext_test_info_ops.tmp" );
	}
	if( has_image_file != 0 )
	{
		remove(
		 "fsext_test_info_image.tmp" );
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

	FSEXT_TEST_RUN(
	 "info_handle_system_string_copy_from_64_bit_in_decimal",
	 fsext_test_tools_info_handle_copy_from_64_bit_in_decimal );

	FSEXT_TEST_RUN(
	 "info_handle_initialize",
	 fsext_test_tools_info_handle_initialize );

	FSEXT_TEST_RUN(
	 "info_handle_formatters",
	 fsext_test_tools_info_handle_formatters );

	FSEXT_TEST_RUN(
	 "info_handle_operations",
	 fsext_test_tools_info_handle_operations );

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
