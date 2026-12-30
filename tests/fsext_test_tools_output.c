/*
 * Tools output functions test program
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
#include <narrow_string.h>
#include <system_string.h>
#include <types.h>

#include <stdio.h>

#if defined( HAVE_IO_H ) || defined( WINAPI )
#include <io.h>
#endif

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "fsext_test_libcerror.h"
#include "fsext_test_macros.h"
#include "fsext_test_unused.h"

#include "../fsexttools/fsexttools_output.h"

/* Tests the fsexttools_output_initialize function
 * Returns 1 if successful or 0 if not
 */
int fsext_test_tools_output_initialize(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = fsexttools_output_initialize(
	          _IONBF,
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
	result = fsexttools_output_initialize(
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the fsexttools_output_copyright_fprint function
 * Returns 1 if successful or 0 if not
 */
int fsext_test_tools_output_copyright_fprint(
     void )
{
	char buffer[ 512 ];

	FILE *file_stream = NULL;
	size_t read_count = 0;
	int has_temp_file = 0;
	int result        = 0;

	/* Test error cases
	 * The function should return without printing anything
	 */
	fsexttools_output_copyright_fprint(
	 NULL );

	/* Test printing the copyright information
	 */
	file_stream = file_stream_open(
	               "fsext_test_tools_output.log",
	               FILE_STREAM_OPEN_WRITE );

	FSEXT_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	has_temp_file = 1;

	fsexttools_output_copyright_fprint(
	 file_stream );

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	file_stream = file_stream_open(
	               "fsext_test_tools_output.log",
	               FILE_STREAM_OPEN_READ );

	FSEXT_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	read_count = file_stream_read(
	              file_stream,
	              buffer,
	              sizeof( buffer ) );

	FSEXT_TEST_ASSERT_GREATER_THAN_INT(
	 "read_count",
	 (int) read_count,
	 0 );

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	remove(
	 "fsext_test_tools_output.log" );

	has_temp_file = 0;

	return( 1 );

on_error:
	if( file_stream != NULL )
	{
		file_stream_close(
		 file_stream );
	}
	if( has_temp_file != 0 )
	{
		remove(
		 "fsext_test_tools_output.log" );
	}
	return( 0 );
}

/* Tests the fsexttools_output_version_fprint and fsexttools_output_version_detailed_fprint functions
 * Returns 1 if successful or 0 if not
 */
int fsext_test_tools_output_version_fprint(
     void )
{
	char buffer[ 512 ];

	FILE *file_stream = NULL;
	size_t read_count = 0;
	int has_temp_file = 0;
	int result        = 0;

	/* Test error cases
	 * The functions should return without printing anything
	 */
	fsexttools_output_version_fprint(
	 NULL,
	 "fsexttest" );

	fsexttools_output_version_fprint(
	 stdout,
	 NULL );

	fsexttools_output_version_detailed_fprint(
	 NULL,
	 "fsexttest" );

	fsexttools_output_version_detailed_fprint(
	 stdout,
	 NULL );

	/* Test printing the version information
	 */
	file_stream = file_stream_open(
	               "fsext_test_tools_output.log",
	               FILE_STREAM_OPEN_WRITE );

	FSEXT_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	has_temp_file = 1;

	fsexttools_output_version_fprint(
	 file_stream,
	 "fsexttest" );

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	file_stream = file_stream_open(
	               "fsext_test_tools_output.log",
	               FILE_STREAM_OPEN_READ );

	FSEXT_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	read_count = file_stream_read(
	              file_stream,
	              buffer,
	              sizeof( buffer ) );

	FSEXT_TEST_ASSERT_GREATER_THAN_INT(
	 "read_count",
	 (int) read_count,
	 0 );

	result = narrow_string_compare(
	          buffer,
	          "fsexttest",
	          9 );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test printing the detailed version information
	 */
	file_stream = file_stream_open(
	               "fsext_test_tools_output.log",
	               FILE_STREAM_OPEN_WRITE );

	FSEXT_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	fsexttools_output_version_detailed_fprint(
	 file_stream,
	 "fsexttest" );

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	file_stream = file_stream_open(
	               "fsext_test_tools_output.log",
	               FILE_STREAM_OPEN_READ );

	FSEXT_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	read_count = file_stream_read(
	              file_stream,
	              buffer,
	              sizeof( buffer ) );

	FSEXT_TEST_ASSERT_GREATER_THAN_INT(
	 "read_count",
	 (int) read_count,
	 0 );

	result = narrow_string_compare(
	          buffer,
	          "fsexttest",
	          9 );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	remove(
	 "fsext_test_tools_output.log" );

	has_temp_file = 0;

	return( 1 );

on_error:
	if( file_stream != NULL )
	{
		file_stream_close(
		 file_stream );
	}
	if( has_temp_file != 0 )
	{
		remove(
		 "fsext_test_tools_output.log" );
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
	 "fsexttools_output_initialize",
	 fsext_test_tools_output_initialize );

	FSEXT_TEST_RUN(
	 "fsexttools_output_copyright_fprint",
	 fsext_test_tools_output_copyright_fprint );

	FSEXT_TEST_RUN(
	 "fsexttools_output_version_fprint",
	 fsext_test_tools_output_version_fprint );

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
