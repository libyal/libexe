/*
 * Library section type test program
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
#include <system_string.h>
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#if defined( HAVE_STRING_H ) || defined( WINAPI )
#include <string.h>
#endif

#include "exe_test_getopt.h"
#include "exe_test_libbfio.h"
#include "exe_test_libcerror.h"
#include "exe_test_libexe.h"
#include "exe_test_macros.h"
#include "exe_test_memory.h"
#include "exe_test_unused.h"

#include "../libexe/libexe_file.h"
#include "../libexe/libexe_io_handle.h"
#include "../libexe/libexe_section.h"
#include "../libexe/libexe_section_descriptor.h"

#define EXE_TEST_SECTION_TEST_NAME	"TESTSECT"

#define EXE_TEST_SECTION_READ_BUFFER_SIZE	4096

#if defined( __GNUC__ ) && !defined( LIBEXE_DLL_IMPORT )

/* Creates a section with a descriptor name for testing
 * Returns 1 if successful or -1 on error
 */
static int exe_test_section_create(
     libexe_section_t **section,
     libexe_io_handle_t *io_handle,
     libexe_section_descriptor_t *section_descriptor,
     libcerror_error_t **error )
{
	static char *function = "exe_test_section_create";

	if( section_descriptor->name[ 0 ] == 0 )
	{
		if( memory_copy(
		     section_descriptor->name,
		     EXE_TEST_SECTION_TEST_NAME,
		     sizeof( EXE_TEST_SECTION_TEST_NAME ) ) == NULL )
		{
			libcerror_error_set(
			 error,
			 LIBCERROR_ERROR_DOMAIN_MEMORY,
			 LIBCERROR_MEMORY_ERROR_COPY_FAILED,
			 "%s: unable to copy descriptor name.",
			 function );

			return( -1 );
		}
		section_descriptor->name[ 8 ] = 0;

		section_descriptor->name_size = narrow_string_length(
		                                   section_descriptor->name );

		if( section_descriptor->name_size > 0 )
		{
			section_descriptor->name_size += 1;
		}
	}
	if( libexe_section_initialize(
	     section,
	     io_handle,
	     NULL,
	     section_descriptor,
	     error ) != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_INITIALIZE_FAILED,
		 "%s: unable to create section.",
		 function );

		return( -1 );
	}
	return( 1 );
}

/* Tests the libexe_section_initialize function
 * Returns 1 if successful or 0 if not
 */
int exe_test_section_initialize(
     void )
{
	libcerror_error_t *error                  = NULL;
	libexe_io_handle_t *io_handle             = NULL;
	libexe_section_descriptor_t *section_descriptor = NULL;
	libexe_section_t *section                 = NULL;
	int result                                = 0;

#if defined( HAVE_EXE_TEST_MEMORY )
	int number_of_malloc_fail_tests = 1;
	int number_of_memset_fail_tests = 1;
	int test_number                 = 0;
#endif

	/* Test error cases
	 */
	result = libexe_section_initialize(
	          NULL,
	          NULL,
	          NULL,
	          NULL,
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

	section = (libexe_section_t *) 0x12345678UL;

	result = libexe_section_initialize(
	          &section,
	          NULL,
	          NULL,
	          NULL,
	          &error );

	EXE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	section = NULL;

	EXE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libexe_section_initialize(
	          &section,
	          NULL,
	          NULL,
	          NULL,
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

	/* Initialize test
	 */
	result = libexe_io_handle_initialize(
	          &io_handle,
	          &error );

	EXE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EXE_TEST_ASSERT_IS_NOT_NULL(
	 "io_handle",
	 io_handle );

	EXE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libexe_section_descriptor_initialize(
	          &section_descriptor,
	          &error );

	EXE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EXE_TEST_ASSERT_IS_NOT_NULL(
	 "section_descriptor",
	 section_descriptor );

	EXE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#if defined( HAVE_EXE_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test libexe_section_initialize with malloc failing
		 */
		exe_test_malloc_attempts_before_fail = test_number;

		result = libexe_section_initialize(
		          &section,
		          io_handle,
		          NULL,
		          section_descriptor,
		          &error );

		if( exe_test_malloc_attempts_before_fail != -1 )
		{
			exe_test_malloc_attempts_before_fail = -1;

			if( section != NULL )
			{
				libexe_section_free(
				 &section,
				 NULL );
			}
		}
		else
		{
			EXE_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			EXE_TEST_ASSERT_IS_NULL(
			 "section",
			 section );

			EXE_TEST_ASSERT_IS_NOT_NULL(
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
		/* Test libexe_section_initialize with memset failing
		 */
		exe_test_memset_attempts_before_fail = test_number;

		result = libexe_section_initialize(
		          &section,
		          io_handle,
		          NULL,
		          section_descriptor,
		          &error );

		if( exe_test_memset_attempts_before_fail != -1 )
		{
			exe_test_memset_attempts_before_fail = -1;

			if( section != NULL )
			{
				libexe_section_free(
				 &section,
				 NULL );
			}
		}
		else
		{
			EXE_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			EXE_TEST_ASSERT_IS_NULL(
			 "section",
			 section );

			EXE_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( HAVE_EXE_TEST_MEMORY ) */

	/* Test regular cases
	 */
	result = exe_test_section_create(
	          &section,
	          io_handle,
	          section_descriptor,
	          &error );

	EXE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EXE_TEST_ASSERT_IS_NOT_NULL(
	 "section",
	 section );

	EXE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Clean up
	 */
	result = libexe_section_free(
	          &section,
	          &error );

	EXE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EXE_TEST_ASSERT_IS_NULL(
	 "section",
	 section );

	EXE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libexe_section_descriptor_free(
	          &section_descriptor,
	          &error );

	EXE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EXE_TEST_ASSERT_IS_NULL(
	 "section_descriptor",
	 section_descriptor );

	EXE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libexe_io_handle_free(
	          &io_handle,
	          &error );

	EXE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EXE_TEST_ASSERT_IS_NULL(
	 "io_handle",
	 io_handle );

	EXE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( section != NULL )
	{
		libexe_section_free(
		 &section,
		 NULL );
	}
	if( section_descriptor != NULL )
	{
		libexe_section_descriptor_free(
		 &section_descriptor,
		 NULL );
	}
	if( io_handle != NULL )
	{
		libexe_io_handle_free(
		 &io_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libexe_section_get_name_size function
 * Returns 1 if successful or 0 if not
 */
int exe_test_section_get_name_size(
     void )
{
	libcerror_error_t *error                  = NULL;
	libexe_section_descriptor_t *section_descriptor = NULL;
	libexe_section_t *section                 = NULL;
	size_t string_size                        = 0;
	int result                                = 0;

	/* Initialize test
	 */
	result = libexe_section_descriptor_initialize(
	          &section_descriptor,
	          &error );

	EXE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EXE_TEST_ASSERT_IS_NOT_NULL(
	 "section_descriptor",
	 section_descriptor );

	EXE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = exe_test_section_create(
	          &section,
	          NULL,
	          section_descriptor,
	          &error );

	EXE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EXE_TEST_ASSERT_IS_NOT_NULL(
	 "section",
	 section );

	EXE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libexe_section_get_name_size(
	          NULL,
	          &string_size,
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

	result = libexe_section_get_name_size(
	          section,
	          NULL,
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

	/* Test regular cases
	 */
	result = libexe_section_get_name_size(
	          section,
	          &string_size,
	          &error );

	EXE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EXE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EXE_TEST_ASSERT_EQUAL_SIZE(
	 "string_size",
	 string_size,
	 (size_t) 9 );

	/* Clean up
	 */
	result = libexe_section_free(
	          &section,
	          &error );

	EXE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EXE_TEST_ASSERT_IS_NULL(
	 "section",
	 section );

	EXE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libexe_section_descriptor_free(
	          &section_descriptor,
	          &error );

	EXE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EXE_TEST_ASSERT_IS_NULL(
	 "section_descriptor",
	 section_descriptor );

	EXE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( section != NULL )
	{
		libexe_section_free(
		 &section,
		 NULL );
	}
	if( section_descriptor != NULL )
	{
		libexe_section_descriptor_free(
		 &section_descriptor,
		 NULL );
	}
	return( 0 );
}

/* Tests the libexe_section_get_name function
 * Returns 1 if successful or 0 if not
 */
int exe_test_section_get_name(
     void )
{
	libcerror_error_t *error                  = NULL;
	libexe_section_descriptor_t *section_descriptor = NULL;
	libexe_section_t *section                 = NULL;
	char string[ 11 ]                        = { 0 };
	int result                                = 0;

	/* Initialize test
	 */
	result = libexe_section_descriptor_initialize(
	          &section_descriptor,
	          &error );

	EXE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EXE_TEST_ASSERT_IS_NOT_NULL(
	 "section_descriptor",
	 section_descriptor );

	EXE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = exe_test_section_create(
	          &section,
	          NULL,
	          section_descriptor,
	          &error );

	EXE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EXE_TEST_ASSERT_IS_NOT_NULL(
	 "section",
	 section );

	EXE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libexe_section_get_name(
	          NULL,
	          string,
	          sizeof( string ),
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

	result = libexe_section_get_name(
	          section,
	          string,
	          (size_t) 8,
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

	/* Test regular cases
	 */
	string[ 0 ] = 0;

	result = libexe_section_get_name(
	          section,
	          string,
	          sizeof( string ),
	          &error );

	EXE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EXE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EXE_TEST_ASSERT_EQUAL_INT(
	 "string comparison",
	 (int) narrow_string_compare(
	          string,
	          EXE_TEST_SECTION_TEST_NAME,
	          sizeof( EXE_TEST_SECTION_TEST_NAME ) ),
	 0 );

	/* Clean up
	 */
	result = libexe_section_free(
	          &section,
	          &error );

	EXE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EXE_TEST_ASSERT_IS_NULL(
	 "section",
	 section );

	EXE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libexe_section_descriptor_free(
	          &section_descriptor,
	          &error );

	EXE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EXE_TEST_ASSERT_IS_NULL(
	 "section_descriptor",
	 section_descriptor );

	EXE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( section != NULL )
	{
		libexe_section_free(
		 &section,
		 NULL );
	}
	if( section_descriptor != NULL )
	{
		libexe_section_descriptor_free(
		 &section_descriptor,
		 NULL );
	}
	return( 0 );
}

/* Tests the libexe_section_get_utf8_name_size function
 * Returns 1 if successful or 0 if not
 */
int exe_test_section_get_utf8_name_size(
     void )
{
	libcerror_error_t *error                  = NULL;
	libexe_io_handle_t *io_handle             = NULL;
	libexe_section_descriptor_t *section_descriptor = NULL;
	libexe_section_t *section                 = NULL;
	size_t utf8_string_size                   = 0;
	int result                                = 0;

	/* Test error case with missing IO handle
	 */
	result = libexe_section_descriptor_initialize(
	          &section_descriptor,
	          &error );

	EXE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EXE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = exe_test_section_create(
	          &section,
	          NULL,
	          section_descriptor,
	          &error );

	EXE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EXE_TEST_ASSERT_IS_NOT_NULL(
	 "section",
	 section );

	result = libexe_section_get_utf8_name_size(
	          section,
	          &utf8_string_size,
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

	result = libexe_section_free(
	          &section,
	          &error );

	EXE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libexe_section_descriptor_free(
	          &section_descriptor,
	          &error );

	EXE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EXE_TEST_ASSERT_IS_NULL(
	 "section_descriptor",
	 section_descriptor );

	EXE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Initialize test
	 */
	result = libexe_io_handle_initialize(
	          &io_handle,
	          &error );

	EXE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EXE_TEST_ASSERT_IS_NOT_NULL(
	 "io_handle",
	 io_handle );

	result = libexe_section_descriptor_initialize(
	          &section_descriptor,
	          &error );

	EXE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EXE_TEST_ASSERT_IS_NOT_NULL(
	 "section_descriptor",
	 section_descriptor );

	EXE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = exe_test_section_create(
	          &section,
	          io_handle,
	          section_descriptor,
	          &error );

	EXE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EXE_TEST_ASSERT_IS_NOT_NULL(
	 "section",
	 section );

	/* Test error cases
	 */
	result = libexe_section_get_utf8_name_size(
	          NULL,
	          &utf8_string_size,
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

	result = libexe_section_get_utf8_name_size(
	          section,
	          NULL,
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

	/* Test regular cases
	 */
	result = libexe_section_get_utf8_name_size(
	          section,
	          &utf8_string_size,
	          &error );

	EXE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EXE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EXE_TEST_ASSERT_EQUAL_SIZE(
	 "utf8_string_size",
	 utf8_string_size,
	 (size_t) 9 );

	/* Clean up
	 */
	result = libexe_section_free(
	          &section,
	          &error );

	EXE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EXE_TEST_ASSERT_IS_NULL(
	 "section",
	 section );

	EXE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libexe_section_descriptor_free(
	          &section_descriptor,
	          &error );

	EXE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EXE_TEST_ASSERT_IS_NULL(
	 "section_descriptor",
	 section_descriptor );

	result = libexe_io_handle_free(
	          &io_handle,
	          &error );

	EXE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EXE_TEST_ASSERT_IS_NULL(
	 "io_handle",
	 io_handle );

	EXE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( section != NULL )
	{
		libexe_section_free(
		 &section,
		 NULL );
	}
	if( section_descriptor != NULL )
	{
		libexe_section_descriptor_free(
		 &section_descriptor,
		 NULL );
	}
	if( io_handle != NULL )
	{
		libexe_io_handle_free(
		 &io_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libexe_section_get_utf8_name function
 * Returns 1 if successful or 0 if not
 */
int exe_test_section_get_utf8_name(
     void )
{
	libcerror_error_t *error                  = NULL;
	libexe_io_handle_t *io_handle             = NULL;
	libexe_section_descriptor_t *section_descriptor = NULL;
	libexe_section_t *section                 = NULL;
	uint8_t utf8_string[ 11 ]                = { 0 };
	int result                                = 0;

	/* Initialize test
	 */
	result = libexe_io_handle_initialize(
	          &io_handle,
	          &error );

	EXE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EXE_TEST_ASSERT_IS_NOT_NULL(
	 "io_handle",
	 io_handle );

	result = libexe_section_descriptor_initialize(
	          &section_descriptor,
	          &error );

	EXE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EXE_TEST_ASSERT_IS_NOT_NULL(
	 "section_descriptor",
	 section_descriptor );

	EXE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = exe_test_section_create(
	          &section,
	          io_handle,
	          section_descriptor,
	          &error );

	EXE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EXE_TEST_ASSERT_IS_NOT_NULL(
	 "section",
	 section );

	/* Test error cases
	 */
	result = libexe_section_get_utf8_name(
	          NULL,
	          utf8_string,
	          sizeof( utf8_string ),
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

	result = libexe_section_get_utf8_name(
	          section,
	          utf8_string,
	          (size_t) 8,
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

	/* Test regular cases
	 */
	memset(
	 utf8_string,
	 0,
	 sizeof( utf8_string ) );

	result = libexe_section_get_utf8_name(
	          section,
	          utf8_string,
	          sizeof( utf8_string ),
	          &error );

	EXE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EXE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EXE_TEST_ASSERT_EQUAL_INT(
	 "utf8_string comparison",
	 (int) memcmp(
	          utf8_string,
	          EXE_TEST_SECTION_TEST_NAME,
	          sizeof( EXE_TEST_SECTION_TEST_NAME ) ),
	 0 );

	/* Clean up
	 */
	result = libexe_section_free(
	          &section,
	          &error );

	EXE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EXE_TEST_ASSERT_IS_NULL(
	 "section",
	 section );

	EXE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libexe_section_descriptor_free(
	          &section_descriptor,
	          &error );

	EXE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EXE_TEST_ASSERT_IS_NULL(
	 "section_descriptor",
	 section_descriptor );

	result = libexe_io_handle_free(
	          &io_handle,
	          &error );

	EXE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EXE_TEST_ASSERT_IS_NULL(
	 "io_handle",
	 io_handle );

	EXE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( section != NULL )
	{
		libexe_section_free(
		 &section,
		 NULL );
	}
	if( section_descriptor != NULL )
	{
		libexe_section_descriptor_free(
		 &section_descriptor,
		 NULL );
	}
	if( io_handle != NULL )
	{
		libexe_io_handle_free(
		 &io_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libexe_section_get_utf16_name_size function
 * Returns 1 if successful or 0 if not
 */
int exe_test_section_get_utf16_name_size(
     void )
{
	libcerror_error_t *error                  = NULL;
	libexe_io_handle_t *io_handle             = NULL;
	libexe_section_descriptor_t *section_descriptor = NULL;
	libexe_section_t *section                 = NULL;
	size_t utf16_string_size                  = 0;
	int result                                = 0;

	/* Initialize test
	 */
	result = libexe_io_handle_initialize(
	          &io_handle,
	          &error );

	EXE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EXE_TEST_ASSERT_IS_NOT_NULL(
	 "io_handle",
	 io_handle );

	result = libexe_section_descriptor_initialize(
	          &section_descriptor,
	          &error );

	EXE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EXE_TEST_ASSERT_IS_NOT_NULL(
	 "section_descriptor",
	 section_descriptor );

	EXE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = exe_test_section_create(
	          &section,
	          io_handle,
	          section_descriptor,
	          &error );

	EXE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EXE_TEST_ASSERT_IS_NOT_NULL(
	 "section",
	 section );

	/* Test error cases
	 */
	result = libexe_section_get_utf16_name_size(
	          NULL,
	          &utf16_string_size,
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

	result = libexe_section_get_utf16_name_size(
	          section,
	          NULL,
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

	/* Test regular cases
	 */
	result = libexe_section_get_utf16_name_size(
	          section,
	          &utf16_string_size,
	          &error );

	EXE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EXE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EXE_TEST_ASSERT_EQUAL_SIZE(
	 "utf16_string_size",
	 utf16_string_size,
	 (size_t) 9 );

	/* Clean up
	 */
	result = libexe_section_free(
	          &section,
	          &error );

	EXE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EXE_TEST_ASSERT_IS_NULL(
	 "section",
	 section );

	EXE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libexe_section_descriptor_free(
	          &section_descriptor,
	          &error );

	EXE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EXE_TEST_ASSERT_IS_NULL(
	 "section_descriptor",
	 section_descriptor );

	result = libexe_io_handle_free(
	          &io_handle,
	          &error );

	EXE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EXE_TEST_ASSERT_IS_NULL(
	 "io_handle",
	 io_handle );

	EXE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( section != NULL )
	{
		libexe_section_free(
		 &section,
		 NULL );
	}
	if( section_descriptor != NULL )
	{
		libexe_section_descriptor_free(
		 &section_descriptor,
		 NULL );
	}
	if( io_handle != NULL )
	{
		libexe_io_handle_free(
		 &io_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libexe_section_get_utf16_name function
 * Returns 1 if successful or 0 if not
 */
int exe_test_section_get_utf16_name(
     void )
{
	libcerror_error_t *error                  = NULL;
	libexe_io_handle_t *io_handle             = NULL;
	libexe_section_descriptor_t *section_descriptor = NULL;
	libexe_section_t *section                 = NULL;
	uint16_t utf16_string[ 10 ]               = { 0 };
	int result                                = 0;

	/* Initialize test
	 */
	result = libexe_io_handle_initialize(
	          &io_handle,
	          &error );

	EXE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EXE_TEST_ASSERT_IS_NOT_NULL(
	 "io_handle",
	 io_handle );

	result = libexe_section_descriptor_initialize(
	          &section_descriptor,
	          &error );

	EXE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EXE_TEST_ASSERT_IS_NOT_NULL(
	 "section_descriptor",
	 section_descriptor );

	EXE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = exe_test_section_create(
	          &section,
	          io_handle,
	          section_descriptor,
	          &error );

	EXE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EXE_TEST_ASSERT_IS_NOT_NULL(
	 "section",
	 section );

	/* Test error cases
	 */
	result = libexe_section_get_utf16_name(
	          NULL,
	          utf16_string,
	          sizeof( utf16_string ),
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

	result = libexe_section_get_utf16_name(
	          section,
	          utf16_string,
	          (size_t) 4,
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

	/* Test regular cases
	 */
	memset(
	 utf16_string,
	 0,
	 sizeof( utf16_string ) );

	result = libexe_section_get_utf16_name(
	          section,
	          utf16_string,
	          sizeof( utf16_string ),
	          &error );

	EXE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EXE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EXE_TEST_ASSERT_EQUAL_UINT16(
	 "utf16_string[ 0 ]",
	 utf16_string[ 0 ],
	 (uint16_t) 0x54 );

	EXE_TEST_ASSERT_EQUAL_UINT16(
	 "utf16_string[ 1 ]",
	 utf16_string[ 1 ],
	 (uint16_t) 0x45 );

	EXE_TEST_ASSERT_EQUAL_UINT16(
	 "utf16_string[ 8 ]",
	 utf16_string[ 8 ],
	 (uint16_t) 0x00 );

	/* Clean up
	 */
	result = libexe_section_free(
	          &section,
	          &error );

	EXE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EXE_TEST_ASSERT_IS_NULL(
	 "section",
	 section );

	EXE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libexe_section_descriptor_free(
	          &section_descriptor,
	          &error );

	EXE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EXE_TEST_ASSERT_IS_NULL(
	 "section_descriptor",
	 section_descriptor );

	result = libexe_io_handle_free(
	          &io_handle,
	          &error );

	EXE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EXE_TEST_ASSERT_IS_NULL(
	 "io_handle",
	 io_handle );

	EXE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( section != NULL )
	{
		libexe_section_free(
		 &section,
		 NULL );
	}
	if( section_descriptor != NULL )
	{
		libexe_section_descriptor_free(
		 &section_descriptor,
		 NULL );
	}
	if( io_handle != NULL )
	{
		libexe_io_handle_free(
		 &io_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libexe_section_read_buffer, libexe_section_read_buffer_at_offset,
 * libexe_section_seek_offset, libexe_section_get_offset, libexe_section_get_size,
 * libexe_section_get_start_offset, libexe_section_get_virtual_address and
 * libexe_section_get_data_file_io_handle functions using a source executable
 * Returns 1 if successful or 0 if not
 */
int exe_test_section_read(
     libexe_file_t *file,
     libbfio_handle_t *file_io_handle )
{
	static char *function                              = "exe_test_section_read";
	uint8_t buffer[ EXE_TEST_SECTION_READ_BUFFER_SIZE ] = { 0 };
	libcerror_error_t *error                            = NULL;
	libbfio_handle_t *data_file_io_handle               = NULL;
	libexe_section_t *section                           = NULL;
	off64_t offset                                      = 0;
	size64_t data_size                                  = 0;
	int64_t new_offset                                  = 0;
	size_t buffer_size                                  = 0;
	ssize_t read_count                                  = 0;
	uint32_t virtual_address                            = 0;
	int result                                          = 0;

	if( file == NULL )
	{
		libcerror_error_set(
		 &error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid file.",
		 function );

		return( -1 );
	}
	if( file_io_handle == NULL )
	{
		libcerror_error_set(
		 &error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid file IO handle.",
		 function );

		return( -1 );
	}
	result = libexe_file_get_section_by_index(
	          file,
	          0,
	          &section,
	          &error );

	EXE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EXE_TEST_ASSERT_IS_NOT_NULL(
	 "section",
	 section );

	EXE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libexe_section_get_size(
	          NULL,
	          &data_size,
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

	result = libexe_section_get_size(
	          section,
	          NULL,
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

	result = libexe_section_get_start_offset(
	          NULL,
	          &offset,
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

	/* Test regular cases
	 */
	result = libexe_section_get_size(
	          section,
	          &data_size,
	          &error );

	EXE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EXE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EXE_TEST_ASSERT_NOT_EQUAL_INT64(
	 "data_size",
	 (int64_t) data_size,
	 (int64_t) 0 );

	result = libexe_section_get_start_offset(
	          section,
	          &offset,
	          &error );

	EXE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EXE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EXE_TEST_ASSERT_NOT_EQUAL_INT64(
	 "offset",
	 (int64_t) offset,
	 (int64_t) -1 );

	result = libexe_section_get_virtual_address(
	          section,
	          &virtual_address,
	          &error );

	EXE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EXE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test libexe_section_read_buffer
	 */
	result = libexe_section_read_buffer(
	          NULL,
	          buffer,
	          EXE_TEST_SECTION_READ_BUFFER_SIZE,
	          &error );

	EXE_TEST_ASSERT_EQUAL_SSIZE(
	 "result",
	 (ssize_t) result,
	 (ssize_t) -1 );

	EXE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libexe_section_read_buffer(
	          section,
	          NULL,
	          EXE_TEST_SECTION_READ_BUFFER_SIZE,
	          &error );

	EXE_TEST_ASSERT_EQUAL_SSIZE(
	 "result",
	 (ssize_t) result,
	 (ssize_t) -1 );

	EXE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	buffer_size = (size_t) (
	               ( data_size < (size64_t) EXE_TEST_SECTION_READ_BUFFER_SIZE )
	               ? (int64_t) data_size : (int64_t) EXE_TEST_SECTION_READ_BUFFER_SIZE );

	read_count = libexe_section_read_buffer(
	             section,
	             buffer,
	             buffer_size,
	             &error );

	EXE_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) buffer_size );

	EXE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test libexe_section_read_buffer_at_offset
	 */
	result = libexe_section_read_buffer_at_offset(
	          NULL,
	          buffer,
	          (size_t) 8,
	          0,
	          &error );

	EXE_TEST_ASSERT_EQUAL_SSIZE(
	 "result",
	 (ssize_t) result,
	 (ssize_t) -1 );

	EXE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	read_count = libexe_section_read_buffer_at_offset(
	             NULL,
	             NULL,
	             (size_t) 8,
	             0,
	             &error );

	EXE_TEST_ASSERT_EQUAL_SSIZE(
	 "result",
	 read_count,
	 (ssize_t) -1 );

	EXE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	memset(
	 buffer,
	 0,
	 (size_t) 8 );

	read_count = libexe_section_read_buffer_at_offset(
	             section,
	             buffer,
	             (size_t) 8,
	             0,
	             &error );

	EXE_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 8 );

	EXE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test libexe_section_seek_offset
	 */
	new_offset = (int64_t) libexe_section_seek_offset(
	                   NULL,
	                   0,
	                   SEEK_SET,
	                   &error );

	EXE_TEST_ASSERT_EQUAL_INT64(
	 "new_offset",
	 (int64_t) new_offset,
	 (int64_t) -1 );

	EXE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	new_offset = (int64_t) libexe_section_seek_offset(
	                   section,
	                   (off64_t) buffer_size,
	                   SEEK_SET,
	                   &error );

	EXE_TEST_ASSERT_EQUAL_INT64(
	 "new_offset",
	 (int64_t) new_offset,
	 (int64_t) buffer_size );

	EXE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Seek to the very end of the section data
	 */
	new_offset = (int64_t) libexe_section_seek_offset(
	                   section,
	                   (off64_t) data_size,
	                   SEEK_SET,
	                   &error );

	EXE_TEST_ASSERT_EQUAL_INT64(
	 "new_offset at end",
	 (int64_t) new_offset,
	 (int64_t) data_size );

	EXE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test libexe_section_get_offset
	 */
	result = libexe_section_get_offset(
	          NULL,
	          &offset,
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

	result = libexe_section_get_offset(
	          section,
	          NULL,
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

	result = libexe_section_get_offset(
	          section,
	          &offset,
	          &error );

	EXE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EXE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EXE_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 (int64_t) offset,
	 (int64_t) data_size );

	/* Test libexe_section_get_data_file_io_handle
	 */
	result = libexe_section_get_data_file_io_handle(
	          NULL,
	          &data_file_io_handle,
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

	result = libexe_section_get_data_file_io_handle(
	          section,
	          NULL,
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

	result = libexe_section_get_data_file_io_handle(
	          section,
	          &data_file_io_handle,
	          &error );

	EXE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EXE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EXE_TEST_ASSERT_IS_NOT_NULL(
	 "data_file_io_handle",
	 data_file_io_handle );

	result = libbfio_handle_get_size(
	          data_file_io_handle,
	          &data_size,
	          &error );

	EXE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EXE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Clean up the section data file IO handle created above
	 */
	result = libbfio_handle_free(
	          &data_file_io_handle,
	          &error );

	EXE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EXE_TEST_ASSERT_IS_NULL(
	 "data_file_io_handle",
	 data_file_io_handle );

	EXE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Clean up
	 */
	result = libexe_section_free(
	          &section,
	          &error );

	EXE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EXE_TEST_ASSERT_IS_NULL(
	 "section",
	 section );

	EXE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( section != NULL )
	{
		libexe_section_free(
		 &section,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( __GNUC__ ) && !defined( LIBEXE_DLL_IMPORT ) */

/* Tests the libexe_section_free function
 * Returns 1 if successful or 0 if not
 */
int exe_test_section_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libexe_section_free(
	          NULL,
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

/* The main program
 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
int wmain(
     int argc,
     wchar_t * const argv[] )
#else
int main(
     int argc,
     char * const argv[] )
#endif
{
	libbfio_handle_t *file_io_handle = NULL;
	libcerror_error_t *error         = NULL;
	libexe_file_t *file              = NULL;
	system_character_t *source       = NULL;
	system_integer_t option          = 0;
	size_t string_length             = 0;
	int result                       = 0;

	while( ( option = exe_test_getopt(
	                   argc,
	                   argv,
	                   _SYSTEM_STRING( "" ) ) ) != (system_integer_t) -1 )
	{
		switch( option )
		{
			case (system_integer_t) '?':
			default:
				fprintf(
				 stderr,
				 "Invalid argument: %" PRIs_SYSTEM ".\n",
				 argv[ optind - 1 ] );

				return( EXIT_FAILURE );
		}
	}
	if( optind < argc )
	{
		source = argv[ optind ];
	}

#if defined( __GNUC__ ) && !defined( LIBEXE_DLL_IMPORT )

	EXE_TEST_RUN(
	 "libexe_section_initialize",
	 exe_test_section_initialize );

	EXE_TEST_RUN(
	 "libexe_section_get_name_size",
	 exe_test_section_get_name_size );

	EXE_TEST_RUN(
	 "libexe_section_get_name",
	 exe_test_section_get_name );

	EXE_TEST_RUN(
	 "libexe_section_get_utf8_name_size",
	 exe_test_section_get_utf8_name_size );

	EXE_TEST_RUN(
	 "libexe_section_get_utf8_name",
	 exe_test_section_get_utf8_name );

	EXE_TEST_RUN(
	 "libexe_section_get_utf16_name_size",
	 exe_test_section_get_utf16_name_size );

	EXE_TEST_RUN(
	 "libexe_section_get_utf16_name",
	 exe_test_section_get_utf16_name );

#endif /* defined( __GNUC__ ) && !defined( LIBEXE_DLL_IMPORT ) */

	EXE_TEST_RUN(
	 "libexe_section_free",
	 exe_test_section_free );

#if !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 )

	if( source != NULL )
	{
		result = libbfio_file_initialize(
		          &file_io_handle,
		          &error );

		EXE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		EXE_TEST_ASSERT_IS_NOT_NULL(
		 "file_io_handle",
		 file_io_handle );

		EXE_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		string_length = system_string_length(
		                source );

#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
		result = libbfio_file_set_name_wide(
		          file_io_handle,
		          source,
		          string_length,
		          &error );
#else
		result = libbfio_file_set_name(
		          file_io_handle,
		          source,
		          string_length,
		          &error );
#endif
		EXE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		EXE_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		result = libexe_file_initialize(
		          &file,
		          &error );

		EXE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		EXE_TEST_ASSERT_IS_NOT_NULL(
		 "file",
		 file );

		EXE_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		result = libexe_file_open_file_io_handle(
		          file,
		          file_io_handle,
		          LIBEXE_OPEN_READ,
		          &error );

		EXE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		EXE_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

#if defined( __GNUC__ ) && !defined( LIBEXE_DLL_IMPORT )

		EXE_TEST_RUN_WITH_ARGS(
		 "libexe_section_read",
		 exe_test_section_read,
		 file,
		 file_io_handle );

#endif /* defined( __GNUC__ ) && !defined( LIBEXE_DLL_IMPORT ) */

		/* Clean up
		 */
		result = libexe_file_close(
		          file,
		          &error );

		EXE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );

		result = libexe_file_free(
		          &file,
		          &error );

		EXE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		EXE_TEST_ASSERT_IS_NULL(
		 "file",
		 file );

		EXE_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	if( file_io_handle != NULL )
	{
		result = libbfio_handle_free(
		          &file_io_handle,
		          &error );

		EXE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		EXE_TEST_ASSERT_IS_NULL(
		 "file_io_handle",
		 file_io_handle );

		EXE_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
#endif /* !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 ) */

	return( EXIT_SUCCESS );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( file != NULL )
	{
		libexe_file_free(
		 &file,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	return( EXIT_FAILURE );
}
