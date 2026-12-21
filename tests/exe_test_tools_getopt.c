/*
 * Getopt functions test program
 *
 * Copyright (C) 2011-2026, Joachim Metz <joachim.metz@gmail.com>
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
#include <wide_string.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "exe_test_macros.h"
#include "exe_test_unused.h"

#include "../exetools/exetools_getopt.h"

/* Tests the exetools_getopt function
 * Returns 1 if successful or 0 if not
 */
int exe_test_tools_getopt_exetools_getopt(
     void )
{
	system_character_t *argument_values[ 5 ] = {
		_SYSTEM_STRING( "exeinfo" ),
		_SYSTEM_STRING( "-h" ),
		_SYSTEM_STRING( "-c" ),
		_SYSTEM_STRING( "windows-1252" ),
		_SYSTEM_STRING( "-V" )
	};

	system_character_t *options_string = NULL;
	system_integer_t option            = 0;

#if defined( HAVE_GETOPT )
	/* Prevent getopt from writing error messages to stderr
	 */
	opterr = 0;
#endif

	options_string = _SYSTEM_STRING( "c:hvV" );

	/* Test regular cases
	 */
	optind = 1;

	option = exetools_getopt(
	          5,
	          argument_values,
	          options_string );

	EXE_TEST_ASSERT_EQUAL_INT(
	 "option",
	 (int) option,
	 (int) 'h' );

	option = exetools_getopt(
	          5,
	          argument_values,
	          options_string );

	EXE_TEST_ASSERT_EQUAL_INT(
	 "option",
	 (int) option,
	 (int) 'c' );

	EXE_TEST_ASSERT_IS_NOT_NULL(
	 "optarg",
	 optarg );

	option = exetools_getopt(
	          5,
	          argument_values,
	          options_string );

	EXE_TEST_ASSERT_EQUAL_INT(
	 "option",
	 (int) option,
	 (int) 'V' );

	option = exetools_getopt(
	          5,
	          argument_values,
	          options_string );

	EXE_TEST_ASSERT_EQUAL_INT(
	 "option",
	 (int) option,
	 -1 );

	/* Test error cases
	 */
	optind = 1;

	argument_values[ 1 ] = _SYSTEM_STRING( "-x" );

	option = exetools_getopt(
	          5,
	          argument_values,
	          options_string );

	EXE_TEST_ASSERT_EQUAL_INT(
	 "option",
	 (int) option,
	 (int) '?' );

	return( 1 );

on_error:
	return( 0 );
}

/* Tests the exetools_getopt_get_options_string function
 * Returns 1 if successful or 0 if not
 */
int exe_test_tools_getopt_get_options_string(
     void )
{
	exetools_option_t options[ ] = {
		{ 'c', "codepage", "codepage of ASCII strings" },
		{ 'h', NULL, "shows this help" },
		{ 'v', NULL, "verbose output" },
		{ 'x', "extra", NULL },
		{ 0, "source", "the source file" }
	};
	system_character_t options_string[ 16 ] = { 0 };

	int number_of_options = 0;
	int result            = 0;

	number_of_options = (int) ( sizeof( options ) / sizeof( exetools_option_t ) );

	/* Test error cases
	 */
	result = exetools_getopt_get_options_string(
	          NULL,
	          number_of_options,
	          options_string,
	          sizeof( options_string ) );

	EXE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	result = exetools_getopt_get_options_string(
	          options,
	          number_of_options,
	          NULL,
	          sizeof( options_string ) );

	EXE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	result = exetools_getopt_get_options_string(
	          options,
	          number_of_options,
	          options_string,
	          2 );

	EXE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	result = exetools_getopt_get_options_string(
	          options,
	          number_of_options,
	          options_string,
	          1 );

	EXE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	result = exetools_getopt_get_options_string(
	          options,
	          number_of_options,
	          options_string,
	          4 );

	EXE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	/* Test regular cases
	 */
	result = exetools_getopt_get_options_string(
	          options,
	          number_of_options,
	          options_string,
	          sizeof( options_string ) );

	EXE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	EXE_TEST_ASSERT_EQUAL_INT(
	 "options string comparison",
	 (int) wide_string_compare(
	          options_string,
	          _SYSTEM_STRING( "c:hv" ),
	          4 ),
	 0 );
#else
	EXE_TEST_ASSERT_EQUAL_INT(
	 "options string comparison",
	 (int) narrow_string_compare(
	          options_string,
	          _SYSTEM_STRING( "c:hv" ),
	          4 ),
	 0 );
#endif

	return( 1 );

on_error:
	return( 0 );
}

/* Tests the exetools_getopt_wrapped_fprint function
 * Returns 1 if successful or 0 if not
 */
int exe_test_tools_getopt_wrapped_fprint(
     void )
{
	char line[ 128 ];

	FILE *stream         = NULL;
	int number_of_lines  = 0;

	/* Test error cases
	 * Note that the function returns without printing anything
	 */
	exetools_getopt_wrapped_fprint(
	 NULL,
	 20,
	 0,
	 "",
	 "The quick brown fox jumps over the lazy dog",
	 43 );

	exetools_getopt_wrapped_fprint(
	 stdout,
	 20,
	 0,
	 "",
	 NULL,
	 0 );

	exetools_getopt_wrapped_fprint(
	 stdout,
	 20,
	 0,
	 NULL,
	 "The quick brown fox jumps over the lazy dog",
	 43 );

	/* Test regular cases
	 */
	stream = fopen(
	          "exe_test_tools_getopt.tmp",
	          "w+" );

	EXE_TEST_ASSERT_IS_NOT_NULL(
	 "stream",
	 stream );

	exetools_getopt_wrapped_fprint(
	 stream,
	 20,
	 0,
	 "\t",
	 "The quick brown fox jumps over the lazy dog",
	 43 );

	fseek(
	 stream,
	 0,
	 SEEK_SET );

	while( fgets(
	        line,
	        (size_t) 128,
	        stream ) != NULL )
	{
		number_of_lines++;
	}
	fclose(
	 stream );

	EXE_TEST_ASSERT_GREATER_THAN_INT(
	 "number of lines",
	 number_of_lines,
	 1 );

	return( 1 );

on_error:
	if( stream != NULL )
	{
		fclose(
		 stream );
	}
	return( 0 );
}

/* Tests the exetools_getopt_usage_fprint function
 * Returns 1 if successful or 0 if not
 */
int exe_test_tools_getopt_usage_fprint(
     void )
{
	exetools_option_t options[ ] = {
		{ 'c', "codepage", "codepage of ASCII strings" },
		{ 'h', NULL, "shows this help" },
		{ 0, "source", "the source file" }
	};
	exetools_option_t wrapping_options[ ] = {
		{ 'a', "option-a", "description a" },
		{ 'b', "option-b", "description b" },
		{ 'c', "option-c", "description c" },
		{ 'd', "option-d", "description d" },
		{ 'e', NULL, "description e" },
		{ 'f', NULL, "description f" },
		{ 'g', NULL, "description g" },
		{ 0, "positional-argument-1", "description 1" },
		{ 0, "positional-argument-2", "description 2" },
		{ 0, "positional-argument-3", "description 3" },
		{ 0, "positional-argument-4", "description 4" },
		{ 0, "positional-argument-5", "description 5" },
		{ 0, "positional-argument-6", "description 6" }
	};
	char line[ 128 ];

	FILE *stream                   = NULL;
	int content_found              = 0;
	int number_of_options          = 0;
	int number_of_wrapping_options = 0;

	number_of_options = (int) ( sizeof( options ) / sizeof( exetools_option_t ) );
	number_of_wrapping_options = (int) ( sizeof( wrapping_options ) / sizeof( exetools_option_t ) );

	/* Test error cases
	 * Note that the function returns without printing anything
	 */
	exetools_getopt_usage_fprint(
	 NULL,
	 "exeinfo",
	 "Use exeinfo to determine information about an executable (EXE) file.",
	 options,
	 number_of_options );

	exetools_getopt_usage_fprint(
	 stdout,
	 NULL,
	 "Use exeinfo to determine information about an executable (EXE) file.",
	 options,
	 number_of_options );

	exetools_getopt_usage_fprint(
	 stdout,
	 "exeinfo",
	 "Use exeinfo to determine information about an executable (EXE) file.",
	 NULL,
	 0 );

	/* Test regular cases
	 */
	stream = fopen(
	          "exe_test_tools_getopt.tmp",
	          "w+" );

	EXE_TEST_ASSERT_IS_NOT_NULL(
	 "stream",
	 stream );

	exetools_getopt_usage_fprint(
	 stream,
	 "exeinfo",
	 "Use exeinfo to determine information about an executable (EXE) file.",
	 options,
	 number_of_options );

	fseek(
	 stream,
	 0,
	 SEEK_SET );

	while( fgets(
	        line,
	        (size_t) 128,
	        stream ) != NULL )
	{
		if( strstr(
		         line,
		         "Usage: exeinfo" ) != NULL )
		{
			content_found = 1;
		}
	}
	fclose(
	 stream );

	EXE_TEST_ASSERT_EQUAL_INT(
	 "content found",
	 content_found,
	 1 );

	/* Test regular case with enough options to wrap the usage lines
	 */
	stream = fopen(
	          "exe_test_tools_getopt.tmp",
	          "w" );

	EXE_TEST_ASSERT_IS_NOT_NULL(
	 "stream",
	 stream );

	exetools_getopt_usage_fprint(
	 stream,
	 "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx",
	 "Use exeinfo to determine information about an executable (EXE) file.",
	 wrapping_options,
	 number_of_wrapping_options );

	fclose(
	 stream );

	return( 1 );

on_error:
	if( stream != NULL )
	{
		fclose(
		 stream );
	}
	return( 0 );
}

/* The main program
 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
int wmain(
     int argc EXE_TEST_ATTRIBUTE_UNUSED,
     wchar_t * const argv[] EXE_TEST_ATTRIBUTE_UNUSED )
#else
int main(
     int argc EXE_TEST_ATTRIBUTE_UNUSED,
     char * const argv[] EXE_TEST_ATTRIBUTE_UNUSED )
#endif
{
	EXE_TEST_UNREFERENCED_PARAMETER( argc )
	EXE_TEST_UNREFERENCED_PARAMETER( argv )

	EXE_TEST_RUN(
	 "exetools_getopt",
	 exe_test_tools_getopt_exetools_getopt );

	EXE_TEST_RUN(
	 "exetools_getopt_get_options_string",
	 exe_test_tools_getopt_get_options_string );

	EXE_TEST_RUN(
	 "exetools_getopt_wrapped_fprint",
	 exe_test_tools_getopt_wrapped_fprint );

	EXE_TEST_RUN(
	 "exetools_getopt_usage_fprint",
	 exe_test_tools_getopt_usage_fprint );

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
