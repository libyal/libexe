/*
 * Tools output functions test program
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
#include <types.h>

#include <stdio.h>

#if defined( HAVE_IO_H ) || defined( WINAPI )
#include <io.h>
#endif

#if defined( HAVE_STRING_H ) || defined( WINAPI )
#include <string.h>
#endif

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "exe_test_libcerror.h"
#include "exe_test_macros.h"
#include "exe_test_unused.h"

#include "../exetools/exetools_output.h"

/* Tests the exetools_output_initialize function
 * Returns 1 if successful or 0 if not
 */
int exe_test_tools_output_initialize(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	result = exetools_output_initialize(
	          _IONBF,
	          &error );

	EXE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EXE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error case with an unsupported standard IO mode
	 */
	result = exetools_output_initialize(
	          1234,
	          &error );

	EXE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EXE_TEST_ASSERT_IS_NOT_NULL(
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

/* Tests the exetools_output_copyright_fprint function
 * Returns 1 if successful or 0 if not
 */
int exe_test_tools_output_copyright_fprint(
     void )
{
	char line[ 128 ];
	int content_found = 0;
	FILE *stream      = NULL;

	/* Test regular cases
	 */
	stream = fopen(
	          "exe_test_tools_output.tmp",
	          "w+" );

	EXE_TEST_ASSERT_IS_NOT_NULL(
	 "stream",
	 stream );

	exetools_output_copyright_fprint(
	 stream );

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
		         "Copyright" ) != NULL )
		{
			content_found = 1;
		}
	}
	fclose(
	 stream );

	stream = NULL;

	remove(
	 "exe_test_tools_output.tmp" );

	EXE_TEST_ASSERT_EQUAL_INT(
	 "content_found",
	 content_found,
	 1 );

	/* Test error cases
	 */
	exetools_output_copyright_fprint(
	 NULL );

	return( 1 );

on_error:
	if( stream != NULL )
	{
		fclose(
		 stream );

		remove(
		 "exe_test_tools_output.tmp" );
	}
	return( 0 );
}

/* Tests the exetools_output_version_fprint function
 * Returns 1 if successful or 0 if not
 */
int exe_test_tools_output_version_fprint(
     void )
{
	char line[ 128 ];
	int content_found = 0;
	FILE *stream      = NULL;

	/* Test regular cases
	 */
	stream = fopen(
	          "exe_test_tools_output.tmp",
	          "w+" );

	EXE_TEST_ASSERT_IS_NOT_NULL(
	 "stream",
	 stream );

	exetools_output_version_fprint(
	 stream,
	 "exe_test_tools_output" );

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
		         "exe_test_tools_output" ) != NULL )
		{
			content_found = 1;
		}
	}
	fclose(
	 stream );

	stream = NULL;

	remove(
	 "exe_test_tools_output.tmp" );

	EXE_TEST_ASSERT_EQUAL_INT(
	 "content_found",
	 content_found,
	 1 );

	/* Test error cases
	 */
	exetools_output_version_fprint(
	 NULL,
	 "exe_test_tools_output" );

	exetools_output_version_fprint(
	 stdout,
	 NULL );

	return( 1 );

on_error:
	if( stream != NULL )
	{
		fclose(
		 stream );

		remove(
		 "exe_test_tools_output.tmp" );
	}
	return( 0 );
}

/* Tests the exetools_output_version_detailed_fprint function
 * Returns 1 if successful or 0 if not
 */
int exe_test_tools_output_version_detailed_fprint(
     void )
{
	char line[ 128 ];
	int content_found = 0;
	FILE *stream      = NULL;

	/* Test regular cases
	 */
	stream = fopen(
	          "exe_test_tools_output.tmp",
	          "w+" );

	EXE_TEST_ASSERT_IS_NOT_NULL(
	 "stream",
	 stream );

	exetools_output_version_detailed_fprint(
	 stream,
	 "exe_test_tools_output" );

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
		         "libexe" ) != NULL )
		{
			content_found = 1;
		}
	}
	fclose(
	 stream );

	stream = NULL;

	remove(
	 "exe_test_tools_output.tmp" );

	EXE_TEST_ASSERT_EQUAL_INT(
	 "content_found",
	 content_found,
	 1 );

	/* Test error cases
	 */
	exetools_output_version_detailed_fprint(
	 NULL,
	 "exe_test_tools_output" );

	exetools_output_version_detailed_fprint(
	 stdout,
	 NULL );

	return( 1 );

on_error:
	if( stream != NULL )
	{
		fclose(
		 stream );

		remove(
		 "exe_test_tools_output.tmp" );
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
	 "exetools_output_initialize",
	 exe_test_tools_output_initialize )

	EXE_TEST_RUN(
	 "exetools_output_copyright_fprint",
	 exe_test_tools_output_copyright_fprint )

	EXE_TEST_RUN(
	 "exetools_output_version_fprint",
	 exe_test_tools_output_version_fprint )

	EXE_TEST_RUN(
	 "exetools_output_version_detailed_fprint",
	 exe_test_tools_output_version_detailed_fprint )

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}

