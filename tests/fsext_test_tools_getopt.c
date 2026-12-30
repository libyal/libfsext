/*
 * Tools getopt functions test program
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
#include <wide_string.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "fsext_test_macros.h"
#include "fsext_test_unused.h"

#include "../fsexttools/fsexttools_getopt.h"

/* The test options used by the tests
 */
static const fsexttools_option_t fsext_test_tools_getopt_options[] =
{
	{ 'o', "offset", "Specify the volume offset in bytes" },
	{ 'h', NULL, "Print the usage information" },
	{ 0, "source", "The source volume" },
	{ 'v', NULL, NULL }
};

/* Tests the fsexttools_getopt_get_options_string function
 * Returns 1 if successful or 0 if not
 */
int fsext_test_tools_getopt_get_options_string(
     void )
{
	system_character_t options_string[ 16 ];

	size_t options_string_length = 0;
	int result                   = 0;

	/* Test regular cases
	 */
	result = fsexttools_getopt_get_options_string(
	          fsext_test_tools_getopt_options,
	          4,
	          options_string,
	          sizeof( options_string ) );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	options_string_length = system_string_length(
	                         options_string );

	FSEXT_TEST_ASSERT_EQUAL_SIZE(
	 "options_string_length",
	 options_string_length,
	 (size_t) 3 );

	result = system_string_compare(
	          options_string,
	          _SYSTEM_STRING( "o:h" ),
	          3 );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test without options
	 */
	result = fsexttools_getopt_get_options_string(
	          fsext_test_tools_getopt_options,
	          0,
	          options_string,
	          sizeof( options_string ) );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSEXT_TEST_ASSERT_EQUAL_UINT8(
	 "options_string[ 0 ]",
	 (uint8_t) options_string[ 0 ],
	 0 );

	/* Test error cases
	 */
	result = fsexttools_getopt_get_options_string(
	          NULL,
	          4,
	          options_string,
	          sizeof( options_string ) );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	result = fsexttools_getopt_get_options_string(
	          fsext_test_tools_getopt_options,
	          4,
	          NULL,
	          sizeof( options_string ) );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	result = fsexttools_getopt_get_options_string(
	          fsext_test_tools_getopt_options,
	          4,
	          options_string,
	          0 );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	result = fsexttools_getopt_get_options_string(
	          fsext_test_tools_getopt_options,
	          4,
	          options_string,
	          3 );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	result = fsexttools_getopt_get_options_string(
	          fsext_test_tools_getopt_options,
	          4,
	          options_string,
	          1 );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	result = fsexttools_getopt_get_options_string(
	          fsext_test_tools_getopt_options,
	          4,
	          options_string,
	          2 );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	return( 1 );

on_error:
	return( 0 );
}

/* Tests the fsexttools_getopt_wrapped_fprint function
 * Returns 1 if successful or 0 if not
 */
int fsext_test_tools_getopt_wrapped_fprint(
     void )
{
	char buffer[ 256 ];

	FILE *file_stream   = NULL;
	size_t iterator     = 0;
	size_t read_count   = 0;
	int has_temp_file   = 0;
	int number_of_lines = 0;
	int result          = 0;

	/* Test error cases
	 * The function should return without printing anything
	 */
	fsexttools_getopt_wrapped_fprint(
	 NULL,
	 20,
	 0,
	 "",
	 "The quick brown fox",
	 19 );

	fsexttools_getopt_wrapped_fprint(
	 stdout,
	 0,
	 0,
	 "",
	 "The quick brown fox",
	 19 );

	fsexttools_getopt_wrapped_fprint(
	 stdout,
	 20,
	 -1,
	 "",
	 "The quick brown fox",
	 19 );

	fsexttools_getopt_wrapped_fprint(
	 stdout,
	 20,
	 20,
	 "",
	 "The quick brown fox",
	 19 );

	fsexttools_getopt_wrapped_fprint(
	 stdout,
	 20,
	 0,
	 "",
	 NULL,
	 0 );

	fsexttools_getopt_wrapped_fprint(
	 stdout,
	 20,
	 0,
	 NULL,
	 "The quick brown fox",
	 19 );

	/* Test wrapping text without indentation
	 */
	file_stream = file_stream_open(
	               "fsext_test_tools_getopt.log",
	               FILE_STREAM_OPEN_WRITE );

	FSEXT_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	has_temp_file = 1;

	fsexttools_getopt_wrapped_fprint(
	 file_stream,
	 20,
	 0,
	 "",
	 "The quick brown fox jumps over the lazy dog",
	 43 );

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	file_stream = file_stream_open(
	               "fsext_test_tools_getopt.log",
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
	          "\nThe quick brown fox",
	          20 );

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FSEXT_TEST_ASSERT_EQUAL_UINT8(
	 "buffer[ 21 ]",
	 (uint8_t) buffer[ 21 ],
	 (uint8_t) '\n' );

	for( iterator = 0;
	     iterator < read_count;
	     iterator++ )
	{
		if( buffer[ iterator ] == '\n' )
		{
			number_of_lines++;
		}
	}
	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "number_of_lines",
	 number_of_lines,
	 5 );

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test wrapping text with indentation and long unbroken token
	 */
	file_stream = file_stream_open(
	               "fsext_test_tools_getopt.log",
	               FILE_STREAM_OPEN_WRITE );

	FSEXT_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	fsexttools_getopt_wrapped_fprint(
	 file_stream,
	 20,
	 4,
	 "\t",
	 "The quick brown fox jumps over the lazy dog",
	 43 );

	fsexttools_getopt_wrapped_fprint(
	 file_stream,
	 10,
	 0,
	 "\t",
	 "supercalifragilisticexpialidocious",
	 34 );

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	file_stream = file_stream_open(
	               "fsext_test_tools_getopt.log",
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

	FSEXT_TEST_ASSERT_EQUAL_UINT8(
	 "buffer[ 18 ]",
	 (uint8_t) buffer[ 18 ],
	 (uint8_t) '\t' );

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	remove(
	 "fsext_test_tools_getopt.log" );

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
		 "fsext_test_tools_getopt.log" );
	}
	return( 0 );
}

/* Tests the fsexttools_getopt_usage_fprint function
 * Returns 1 if successful or 0 if not
 */
int fsext_test_tools_getopt_usage_fprint(
     void )
{
	char buffer[ 512 ];

	FILE *file_stream   = NULL;
	char *search_result = NULL;
	size_t read_count   = 0;
	int has_temp_file   = 0;
	int result          = 0;

	/* Test error cases
	 * The function should return without printing anything
	 */
	fsexttools_getopt_usage_fprint(
	 NULL,
	 "fsexttest",
	 "Test description",
	 fsext_test_tools_getopt_options,
	 4 );

	fsexttools_getopt_usage_fprint(
	 stdout,
	 NULL,
	 "Test description",
	 fsext_test_tools_getopt_options,
	 4 );

	fsexttools_getopt_usage_fprint(
	 stdout,
	 "fsexttest",
	 "Test description",
	 NULL,
	 4 );

	/* Test printing usage information
	 */
	file_stream = file_stream_open(
	               "fsext_test_tools_getopt.log",
	               FILE_STREAM_OPEN_WRITE );

	FSEXT_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	has_temp_file = 1;

	fsexttools_getopt_usage_fprint(
	 file_stream,
	 "fsexttest",
	 "Test description",
	 fsext_test_tools_getopt_options,
	 4 );

	fsexttools_getopt_usage_fprint(
	 file_stream,
	 "very_long_program_name_exceeding_seventy_five_characters_for_line_wrap_test",
	 NULL,
	 fsext_test_tools_getopt_options,
	 4 );

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	file_stream = file_stream_open(
	               "fsext_test_tools_getopt.log",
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

	search_result = narrow_string_search_string(
	                 buffer,
	                 "Usage:",
	                 6 );

	FSEXT_TEST_ASSERT_IS_NOT_NULL(
	 "search_result",
	 search_result );

	search_result = narrow_string_search_string(
	                 buffer,
	                 "offset",
	                 6 );

	FSEXT_TEST_ASSERT_IS_NOT_NULL(
	 "search_result",
	 search_result );

	search_result = narrow_string_search_string(
	                 buffer,
	                 "source",
	                 6 );

	FSEXT_TEST_ASSERT_IS_NOT_NULL(
	 "search_result",
	 search_result );

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	FSEXT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	remove(
	 "fsext_test_tools_getopt.log" );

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
		 "fsext_test_tools_getopt.log" );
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
	 "fsexttools_getopt_get_options_string",
	 fsext_test_tools_getopt_get_options_string );

	FSEXT_TEST_RUN(
	 "fsexttools_getopt_wrapped_fprint",
	 fsext_test_tools_getopt_wrapped_fprint );

	FSEXT_TEST_RUN(
	 "fsexttools_getopt_usage_fprint",
	 fsext_test_tools_getopt_usage_fprint );

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
