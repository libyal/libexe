/*
 * Library section_io_handle type test program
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

#include "exe_test_getopt.h"
#include "exe_test_libbfio.h"
#include "exe_test_libcerror.h"
#include "exe_test_libexe.h"
#include "exe_test_macros.h"
#include "exe_test_memory.h"
#include "exe_test_unused.h"

#include "../libexe/libexe_file.h"
#include "../libexe/libexe_section.h"
#include "../libexe/libexe_section_io_handle.h"

#if defined( __GNUC__ ) && !defined( LIBEXE_DLL_IMPORT )

/* Tests the libexe_section_io_handle_free function
 * Returns 1 if successful or 0 if not
 */
int exe_test_section_io_handle_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libexe_section_io_handle_free(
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

/* Tests the section_io_handle functions using a source executable
 * Returns 1 if successful or 0 if not
 */
int exe_test_section_io_handle_read_source(
     system_character_t *source )
{
	libcerror_error_t *error         = NULL;
	libbfio_handle_t *file_io_handle = NULL;
	libexe_file_t *file              = NULL;
	libexe_section_io_handle_t *io_handle  = NULL;
	libexe_section_io_handle_t *io_handle2 = NULL;
	libexe_section_t *section              = NULL;
	uint8_t buffer[ 2 ];
	uint8_t buffer2[ 2 ];
	size64_t size                           = 0;
	size64_t size2                          = 0;
	ssize_t read_count                      = 0;
	off64_t seek_offset                     = 0;
	int number_of_sections                  = 0;
	int result                              = 0;

	if( source == NULL )
	{
		libcerror_error_set(
		 &error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "Invalid source." );

		return( -1 );
	}
	/* Initialize test
	 */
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

#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	result = libbfio_file_set_name_wide(
	          file_io_handle,
	          source,
	          system_string_length(
	           source ),
	          &error );
#else
	result = libbfio_file_set_name(
	          file_io_handle,
	          source,
	          system_string_length(
	           source ),
	          &error );
#endif
	EXE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EXE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libbfio_handle_open(
	          file_io_handle,
	          LIBBFIO_OPEN_READ,
	          &error );

	EXE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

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

	result = libexe_file_get_number_of_sections(
	          file,
	          &number_of_sections,
	          &error );

	EXE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EXE_TEST_ASSERT_GREATER_THAN_INT(
	 "number_of_sections",
	 number_of_sections,
	 0 );

	EXE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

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

	result = libexe_section_get_size(
	          section,
	          &size,
	          &error );

	EXE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EXE_TEST_ASSERT_GREATER_THAN_INT(
	 "size",
	 (int) size,
	 0 );

	EXE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libexe_section_io_handle_initialize(
	          NULL,
	          section,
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

	result = libexe_section_io_handle_initialize(
	          &io_handle,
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

	result = libexe_section_io_handle_clone(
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

	result = libexe_section_io_handle_open(
	          NULL,
	          LIBBFIO_OPEN_READ,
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

	result = libexe_section_io_handle_close(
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

	read_count = libexe_section_io_handle_read(
	             NULL,
	             buffer,
	             (size_t) 2,
	             &error );

	EXE_TEST_ASSERT_EQUAL_INT(
	 "read_count",
	 (int) read_count,
	 -1 );

	EXE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	read_count = libexe_section_io_handle_write(
	             NULL,
	             buffer,
	             (size_t) 2,
	             &error );

	EXE_TEST_ASSERT_EQUAL_INT(
	 "read_count",
	 (int) read_count,
	 -1 );

	EXE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	seek_offset = libexe_section_io_handle_seek_offset(
	              NULL,
	              (off64_t) 0,
	              SEEK_SET,
	              &error );

	EXE_TEST_ASSERT_EQUAL_INT(
	 "seek_offset",
	 (int) seek_offset,
	 (int) -1 );

	EXE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libexe_section_io_handle_exists(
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

	result = libexe_section_io_handle_is_open(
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

	result = libexe_section_io_handle_get_size(
	          NULL,
	          &size2,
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

	result = libexe_section_io_handle_free(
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
	result = libexe_section_io_handle_initialize(
	          &io_handle,
	          section,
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

	result = libexe_section_io_handle_exists(
	          io_handle,
	          &error );

	EXE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EXE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libexe_section_io_handle_is_open(
	          io_handle,
	          &error );

	EXE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EXE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libexe_section_io_handle_clone(
	          &io_handle2,
	          io_handle,
	          &error );

	EXE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EXE_TEST_ASSERT_IS_NOT_NULL(
	 "io_handle2",
	 io_handle2 );

	EXE_TEST_ASSERT_EQUAL_INT(
	 "section",
	 (int) ( io_handle2->section == section ? 1 : 0 ),
	 (int) 1 );

	EXE_TEST_ASSERT_EQUAL_INT(
	 "is_open",
	 (int) io_handle2->is_open,
	 0 );

	EXE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libexe_section_io_handle_free(
	          &io_handle2,
	          &error );

	EXE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EXE_TEST_ASSERT_IS_NULL(
	 "io_handle2",
	 io_handle2 );

	EXE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libexe_section_io_handle_open(
	          io_handle,
	          0,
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

	result = libexe_section_io_handle_open(
	          io_handle,
	          LIBBFIO_OPEN_READ_WRITE,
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

	result = libexe_section_io_handle_open(
	          io_handle,
	          LIBBFIO_OPEN_READ,
	          &error );

	EXE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EXE_TEST_ASSERT_EQUAL_INT(
	 "access_flags",
	 (int) io_handle->access_flags,
	 LIBBFIO_OPEN_READ );

	EXE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libexe_section_io_handle_is_open(
	          io_handle,
	          &error );

	EXE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EXE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libexe_section_io_handle_open(
	          io_handle,
	          LIBBFIO_OPEN_READ,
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

	result = libexe_section_io_handle_get_size(
	          io_handle,
	          &size2,
	          &error );

	EXE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EXE_TEST_ASSERT_EQUAL_INT(
	 "size",
	 (int) size2,
	 (int) size );

	EXE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	read_count = libexe_section_io_handle_read(
	             io_handle,
	             NULL,
	             (size_t) 2,
	             &error );

	EXE_TEST_ASSERT_EQUAL_INT(
	 "read_count",
	 (int) read_count,
	 -1 );

	EXE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	read_count = libexe_section_io_handle_read(
	             io_handle,
	             buffer,
	             (size_t) 0,
	             &error );

	EXE_TEST_ASSERT_EQUAL_INT(
	 "read_count",
	 (int) read_count,
	 0 );

	EXE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	seek_offset = libexe_section_io_handle_seek_offset(
	              io_handle,
	              (off64_t) 0,
	              SEEK_SET,
	              &error );

	EXE_TEST_ASSERT_EQUAL_INT(
	 "seek_offset",
	 (int) seek_offset,
	 0 );

	EXE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	read_count = libexe_section_io_handle_read(
	             io_handle,
	             buffer,
	             (size_t) 2,
	             &error );

	EXE_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 2 );

	EXE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	read_count = libexe_section_read_buffer_at_offset(
	             section,
	             buffer2,
	             (size_t) 2,
	             (off64_t) 0,
	             &error );

	EXE_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 2 );

	EXE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EXE_TEST_ASSERT_EQUAL_INT(
	 "buffer",
	 (int) memory_compare(
	          buffer,
	          buffer2,
	          (size_t) 2 ),
	 (int) 0 );

	seek_offset = libexe_section_io_handle_seek_offset(
	              io_handle,
	              (off64_t) size,
	              SEEK_SET,
	              &error );

	EXE_TEST_ASSERT_EQUAL_INT(
	 "seek_offset",
	 (int) seek_offset,
	 (int) size );

	EXE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	read_count = libexe_section_io_handle_read(
	             io_handle,
	             buffer,
	             (size_t) 2,
	             &error );

	EXE_TEST_ASSERT_EQUAL_INT(
	 "read_count",
	 (int) read_count,
	 0 );

	EXE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	seek_offset = libexe_section_io_handle_seek_offset(
	              io_handle,
	              (off64_t) -1,
	              SEEK_SET,
	              &error );

	EXE_TEST_ASSERT_EQUAL_INT(
	 "seek_offset",
	 (int) seek_offset,
	 (int) -1 );

	EXE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	read_count = libexe_section_io_handle_write(
	             io_handle,
	             buffer,
	             (size_t) 2,
	             &error );

	EXE_TEST_ASSERT_EQUAL_INT(
	 "read_count",
	 (int) read_count,
	 -1 );

	EXE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libexe_section_io_handle_close(
	          io_handle,
	          &error );

	EXE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EXE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libexe_section_io_handle_is_open(
	          io_handle,
	          &error );

	EXE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EXE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libexe_section_io_handle_close(
	          io_handle,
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

	read_count = libexe_section_io_handle_read(
	             io_handle,
	             buffer,
	             (size_t) 2,
	             &error );

	EXE_TEST_ASSERT_EQUAL_INT(
	 "read_count",
	 (int) read_count,
	 -1 );

	EXE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libexe_section_io_handle_free(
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

	result = libexe_file_close(
	          file,
	          &error );

	EXE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EXE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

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

	result = libbfio_handle_close(
	          file_io_handle,
	          &error );

	EXE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EXE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( io_handle != NULL )
	{
		libexe_section_io_handle_free(
		 &io_handle,
		 NULL );
	}
	if( io_handle2 != NULL )
	{
		libexe_section_io_handle_free(
		 &io_handle2,
		 NULL );
	}
	if( section != NULL )
	{
		libexe_section_free(
		 &section,
		 NULL );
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
	return( 0 );
}

#endif /* defined( __GNUC__ ) && !defined( LIBEXE_DLL_IMPORT ) */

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
#if defined( __GNUC__ ) && !defined( LIBEXE_DLL_IMPORT )
	system_character_t *source = NULL;
#endif
	system_integer_t option    = 0;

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
#if defined( __GNUC__ ) && !defined( LIBEXE_DLL_IMPORT )
	if( optind < argc )
	{
		source = argv[ optind ];
	}

	EXE_TEST_RUN(
	 "libexe_section_io_handle_free",
	 exe_test_section_io_handle_free );

	if( source != NULL )
	{
		EXE_TEST_RUN_WITH_ARGS(
		 "libexe_section_io_handle_read_source",
		 exe_test_section_io_handle_read_source,
		 source );
	}
#endif /* defined( __GNUC__ ) && !defined( LIBEXE_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBEXE_DLL_IMPORT )

on_error:
	return( EXIT_FAILURE );

#endif /* defined( __GNUC__ ) && !defined( LIBEXE_DLL_IMPORT ) */
}
