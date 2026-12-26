/*
 * Library io_handle type test program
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

#include "../libexe/libexe_io_handle.h"
#include "../libexe/libexe_section_descriptor.h"

#if defined( __GNUC__ ) && !defined( LIBEXE_DLL_IMPORT )

/* Tests the libexe_io_handle_initialize function
 * Returns 1 if successful or 0 if not
 */
int exe_test_io_handle_initialize(
     void )
{
	libcerror_error_t *error        = NULL;
	libexe_io_handle_t *io_handle   = NULL;
	int result                      = 0;

#if defined( HAVE_EXE_TEST_MEMORY )
	int number_of_malloc_fail_tests = 1;
	int number_of_memset_fail_tests = 1;
	int test_number                 = 0;
#endif

	/* Test regular cases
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

	/* Test error cases
	 */
	result = libexe_io_handle_initialize(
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

	io_handle = (libexe_io_handle_t *) 0x12345678UL;

	result = libexe_io_handle_initialize(
	          &io_handle,
	          &error );

	io_handle = NULL;

	EXE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EXE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#if defined( HAVE_EXE_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test libexe_io_handle_initialize with malloc failing
		 */
		exe_test_malloc_attempts_before_fail = test_number;

		result = libexe_io_handle_initialize(
		          &io_handle,
		          &error );

		if( exe_test_malloc_attempts_before_fail != -1 )
		{
			exe_test_malloc_attempts_before_fail = -1;

			if( io_handle != NULL )
			{
				libexe_io_handle_free(
				 &io_handle,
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
			 "io_handle",
			 io_handle );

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
		/* Test libexe_io_handle_initialize with memset failing
		 */
		exe_test_memset_attempts_before_fail = test_number;

		result = libexe_io_handle_initialize(
		          &io_handle,
		          &error );

		if( exe_test_memset_attempts_before_fail != -1 )
		{
			exe_test_memset_attempts_before_fail = -1;

			if( io_handle != NULL )
			{
				libexe_io_handle_free(
				 &io_handle,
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
			 "io_handle",
			 io_handle );

			EXE_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( HAVE_EXE_TEST_MEMORY ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( io_handle != NULL )
	{
		libexe_io_handle_free(
		 &io_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libexe_io_handle_free function
 * Returns 1 if successful or 0 if not
 */
int exe_test_io_handle_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libexe_io_handle_free(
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

/* Tests the libexe_io_handle_clear function
 * Returns 1 if successful or 0 if not
 */
int exe_test_io_handle_clear(
     void )
{
	libcerror_error_t *error      = NULL;
	libexe_io_handle_t *io_handle = NULL;
	int result                    = 0;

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

	/* Test regular cases
	 */
	result = libexe_io_handle_clear(
	          io_handle,
	          &error );

	EXE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EXE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libexe_io_handle_clear(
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

#if defined( HAVE_EXE_TEST_MEMORY )

	/* Test libexe_io_handle_clear with memset failing
	 */
	exe_test_memset_attempts_before_fail = 0;

	result = libexe_io_handle_clear(
	          io_handle,
	          &error );

	if( exe_test_memset_attempts_before_fail != -1 )
	{
		exe_test_memset_attempts_before_fail = -1;
	}
	else
	{
		EXE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		EXE_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
#endif /* defined( HAVE_EXE_TEST_MEMORY ) */

	/* Clean up
	 */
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
	if( io_handle != NULL )
	{
		libexe_io_handle_free(
		 &io_handle,
		 NULL );
	}
	return( 0 );
}


/* Tests the io_handle read functions using a source executable
 * Returns 1 if successful or 0 if not
 */
int exe_test_io_handle_read_source(
     system_character_t *source )
{
	uint8_t pe_header_offset_data[ 4 ];
	uint8_t segment_data[ 2 ];

	libcdata_array_t *sections_array    = NULL;
	libcerror_error_t *error            = NULL;
	libbfio_handle_t *file_io_handle    = NULL;
	libexe_io_handle_t *io_handle       = NULL;
	libexe_io_handle_t *file_io_handle2 = NULL;
	size64_t file_size                  = 0;
	uint16_t number_of_sections         = 0;
	uint16_t number_of_sections_2       = 0;
	uint32_t pe_header_offset           = 0;
	int number_of_entries               = 0;
	ssize_t read_count                  = 0;
	off64_t seek_offset                 = 0;
	int result                          = 0;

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

	result = libexe_io_handle_initialize(
	          &file_io_handle2,
	          &error );

	EXE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EXE_TEST_ASSERT_IS_NOT_NULL(
	 "file_io_handle2",
	 file_io_handle2 );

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

	result = libbfio_handle_get_size(
	          file_io_handle,
	          &file_size,
	          &error );

	EXE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EXE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EXE_TEST_ASSERT_GREATER_THAN_INT(
	 "file_size",
	 (int) file_size,
	 0 );

	read_count = libbfio_handle_read_buffer_at_offset(
	              file_io_handle,
	              pe_header_offset_data,
	              4,
	              (off64_t) 0x3c,
	              &error );

	EXE_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 4 );

	EXE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	pe_header_offset = (uint32_t) pe_header_offset_data[ 0 ];
	pe_header_offset += (uint32_t) pe_header_offset_data[ 1 ] << 8;
	pe_header_offset += (uint32_t) pe_header_offset_data[ 2 ] << 16;
	pe_header_offset += (uint32_t) pe_header_offset_data[ 3 ] << 24;

	EXE_TEST_ASSERT_GREATER_THAN_INT(
	 "pe_header_offset",
	 (int) pe_header_offset,
	 0 );

	/* Test error cases
	 */
	result = libexe_io_handle_read_file_header(
	          io_handle,
	          file_io_handle,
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

	result = libexe_io_handle_read_extended_header(
	          NULL,
	          file_io_handle,
	          pe_header_offset,
	          &number_of_sections,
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

	result = libexe_io_handle_read_extended_header(
	          io_handle,
	          file_io_handle,
	          pe_header_offset,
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

	result = libexe_io_handle_read_le_header(
	          NULL,
	          file_io_handle,
	          (uint32_t) 0,
	          &number_of_sections,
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

	result = libexe_io_handle_read_le_header(
	          io_handle,
	          file_io_handle,
	          (uint32_t) 0,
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

	result = libexe_io_handle_read_ne_header(
	          NULL,
	          file_io_handle,
	          (uint32_t) 0,
	          &number_of_sections,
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

	result = libexe_io_handle_read_ne_header(
	          io_handle,
	          file_io_handle,
	          (uint32_t) 0,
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

	result = libexe_io_handle_read_pe_header(
	          NULL,
	          file_io_handle,
	          pe_header_offset,
	          &number_of_sections,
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

	result = libexe_io_handle_read_pe_header(
	          io_handle,
	          file_io_handle,
	          pe_header_offset,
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

	result = libexe_io_handle_read_section_table(
	          NULL,
	          file_io_handle,
	          (uint16_t) 1,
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

	result = libexe_io_handle_read_section_table(
	          io_handle,
	          file_io_handle,
	          (uint16_t) 0,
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

	result = libexe_io_handle_read_section_table(
	          io_handle,
	          file_io_handle,
	          (uint16_t) 1,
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

	seek_offset = libexe_io_handle_seek_segment_offset(
	               NULL,
	               file_io_handle,
	               0,
	               0,
	               (off64_t) -1,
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

	seek_offset = libbfio_handle_seek_offset(
	               file_io_handle,
	               (off64_t) file_size,
	               SEEK_SET,
	               &error );

	EXE_TEST_ASSERT_GREATER_THAN_INT(
	 "seek_offset",
	 (int) seek_offset,
	 0 );

	EXE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	read_count = libexe_io_handle_read_segment_data(
	             NULL,
	             file_io_handle,
	             0,
	             0,
	             segment_data,
	             (size_t) 2,
	             0,
	             0,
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

	/* Test regular cases
	 */
	number_of_sections = 0;

	result = libexe_io_handle_read_pe_header(
	          io_handle,
	          file_io_handle,
	          pe_header_offset,
	          &number_of_sections,
	          &error );

	EXE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EXE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EXE_TEST_ASSERT_EQUAL_INT(
	 "executable_type",
	 (int) io_handle->executable_type,
	 LIBEXE_EXECUTABLE_TYPE_PE_COFF );

	EXE_TEST_ASSERT_GREATER_THAN_INT(
	 "number_of_sections",
	 (int) number_of_sections,
	 0 );

	EXE_TEST_ASSERT_IS_NOT_NULL(
	 "coff_header",
	 io_handle->coff_header );

	EXE_TEST_ASSERT_IS_NOT_NULL(
	 "coff_optional_header",
	 io_handle->coff_optional_header );

	result = libcdata_array_initialize(
	          &sections_array,
	          0,
	          &error );

	EXE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EXE_TEST_ASSERT_IS_NOT_NULL(
	 "sections_array",
	 sections_array );

	EXE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libexe_io_handle_read_section_table(
	          io_handle,
	          file_io_handle,
	          number_of_sections,
	          sections_array,
	          &error );

	EXE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EXE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libcdata_array_get_number_of_entries(
	          sections_array,
	          &number_of_entries,
	          &error );

	EXE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EXE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EXE_TEST_ASSERT_EQUAL_INT(
	 "number_of_entries",
	 number_of_entries,
	 (int) number_of_sections );

	number_of_sections_2 = 0;

	result = libexe_io_handle_read_file_header(
	          file_io_handle2,
	          file_io_handle,
	          &number_of_sections_2,
	          &error );

	EXE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EXE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EXE_TEST_ASSERT_EQUAL_INT(
	 "executable_type",
	 (int) file_io_handle2->executable_type,
	 LIBEXE_EXECUTABLE_TYPE_PE_COFF );

	EXE_TEST_ASSERT_EQUAL_INT(
	 "number_of_sections",
	 (int) number_of_sections_2,
	 (int) number_of_sections );

	EXE_TEST_ASSERT_IS_NOT_NULL(
	 "coff_header",
	 file_io_handle2->coff_header );

	EXE_TEST_ASSERT_IS_NOT_NULL(
	 "coff_optional_header",
	 file_io_handle2->coff_optional_header );

/* TODO the LE and NE header data is not available in the test data
 */
	result = libexe_io_handle_read_le_header(
	          io_handle,
	          file_io_handle,
	          (uint32_t) 0,
	          &number_of_sections,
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

	result = libexe_io_handle_read_ne_header(
	          io_handle,
	          file_io_handle,
	          (uint32_t) 0,
	          &number_of_sections,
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

	seek_offset = libbfio_handle_seek_offset(
	               file_io_handle,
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

	read_count = libexe_io_handle_read_segment_data(
	             NULL,
	             file_io_handle,
	             0,
	             0,
	             segment_data,
	             (size_t) 2,
	             0,
	             0,
	             &error );

	EXE_TEST_ASSERT_EQUAL_INT(
	 "read_count",
	 (int) read_count,
	 (int) 2 );

	EXE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EXE_TEST_ASSERT_EQUAL_INT(
	 "segment_data",
	 (int) segment_data[ 0 ],
	 (int) 'M' );

	EXE_TEST_ASSERT_EQUAL_INT(
	 "segment_data",
	 (int) segment_data[ 1 ],
	 (int) 'Z' );

	seek_offset = libexe_io_handle_seek_segment_offset(
	               NULL,
	               file_io_handle,
	               0,
	               0,
	               (off64_t) 1,
	               &error );

	EXE_TEST_ASSERT_EQUAL_INT(
	 "seek_offset",
	 (int) seek_offset,
	 1 );

	EXE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Clean up
	 */
	result = libcdata_array_free(
	          &sections_array,
	          (int (*)(intptr_t **, libcerror_error_t **)) &libexe_section_descriptor_free,
	          &error );

	EXE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EXE_TEST_ASSERT_IS_NULL(
	 "sections_array",
	 sections_array );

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

	result = libexe_io_handle_free(
	          &file_io_handle2,
	          &error );

	EXE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EXE_TEST_ASSERT_IS_NULL(
	 "file_io_handle2",
	 file_io_handle2 );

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
	if( sections_array != NULL )
	{
		libcdata_array_free(
		 &sections_array,
		 (int (*)(intptr_t **, libcerror_error_t **)) &libexe_section_descriptor_free,
		 NULL );
	}
	if( io_handle != NULL )
	{
		libexe_io_handle_free(
		 &io_handle,
		 NULL );
	}
	if( file_io_handle2 != NULL )
	{
		libexe_io_handle_free(
		 &file_io_handle2,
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
	 "libexe_io_handle_initialize",
	 exe_test_io_handle_initialize );

	EXE_TEST_RUN(
	 "libexe_io_handle_free",
	 exe_test_io_handle_free );

	EXE_TEST_RUN(
	 "libexe_io_handle_clear",
	 exe_test_io_handle_clear );

	if( source != NULL )
	{
		EXE_TEST_RUN_WITH_ARGS(
		 "libexe_io_handle_read_source",
		 exe_test_io_handle_read_source,
		 source );
	}
#endif /* defined( __GNUC__ ) && !defined( LIBEXE_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBEXE_DLL_IMPORT )

on_error:
	return( EXIT_FAILURE );

#endif /* defined( __GNUC__ ) && !defined( LIBEXE_DLL_IMPORT ) */
}
