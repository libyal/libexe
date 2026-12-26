/*
 * Library coff_optional_header type test program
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

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#if defined( HAVE_STRING_H ) || defined( WINAPI )
#include <string.h>
#endif

#include "exe_test_functions.h"
#include "exe_test_libbfio.h"
#include "exe_test_libbfio.h"
#include "exe_test_libcerror.h"
#include "exe_test_libexe.h"
#include "exe_test_macros.h"
#include "exe_test_memory.h"
#include "exe_test_unused.h"

#include "../libexe/exe_file_header.h"
#include "../libexe/libexe_coff_optional_header.h"

#if defined( __GNUC__ ) && !defined( LIBEXE_DLL_IMPORT )

/* Tests the libexe_coff_optional_header_initialize function
 * Returns 1 if successful or 0 if not
 */
int exe_test_coff_optional_header_initialize(
     void )
{
	libcerror_error_t *error                            = NULL;
	libexe_coff_optional_header_t *coff_optional_header = NULL;
	int result                                          = 0;

#if defined( HAVE_EXE_TEST_MEMORY )
	int number_of_malloc_fail_tests                     = 1;
	int number_of_memset_fail_tests                     = 1;
	int test_number                                     = 0;
#endif

	/* Test regular cases
	 */
	result = libexe_coff_optional_header_initialize(
	          &coff_optional_header,
	          &error );

	EXE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EXE_TEST_ASSERT_IS_NOT_NULL(
	 "coff_optional_header",
	 coff_optional_header );

	EXE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libexe_coff_optional_header_free(
	          &coff_optional_header,
	          &error );

	EXE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EXE_TEST_ASSERT_IS_NULL(
	 "coff_optional_header",
	 coff_optional_header );

	EXE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libexe_coff_optional_header_initialize(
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

	coff_optional_header = (libexe_coff_optional_header_t *) 0x12345678UL;

	result = libexe_coff_optional_header_initialize(
	          &coff_optional_header,
	          &error );

	coff_optional_header = NULL;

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
		/* Test libexe_coff_optional_header_initialize with malloc failing
		 */
		exe_test_malloc_attempts_before_fail = test_number;

		result = libexe_coff_optional_header_initialize(
		          &coff_optional_header,
		          &error );

		if( exe_test_malloc_attempts_before_fail != -1 )
		{
			exe_test_malloc_attempts_before_fail = -1;

			if( coff_optional_header != NULL )
			{
				libexe_coff_optional_header_free(
				 &coff_optional_header,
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
			 "coff_optional_header",
			 coff_optional_header );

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
		/* Test libexe_coff_optional_header_initialize with memset failing
		 */
		exe_test_memset_attempts_before_fail = test_number;

		result = libexe_coff_optional_header_initialize(
		          &coff_optional_header,
		          &error );

		if( exe_test_memset_attempts_before_fail != -1 )
		{
			exe_test_memset_attempts_before_fail = -1;

			if( coff_optional_header != NULL )
			{
				libexe_coff_optional_header_free(
				 &coff_optional_header,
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
			 "coff_optional_header",
			 coff_optional_header );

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
	if( coff_optional_header != NULL )
	{
		libexe_coff_optional_header_free(
		 &coff_optional_header,
		 NULL );
	}
	return( 0 );
}

/* Tests the libexe_coff_optional_header_free function
 * Returns 1 if successful or 0 if not
 */
int exe_test_coff_optional_header_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libexe_coff_optional_header_free(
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

/* Tests the libexe_coff_optional_header_read_data function
 * Returns 1 if successful or 0 if not
 */
int exe_test_coff_optional_header_read_data(
     void )
{
	libcerror_error_t *error              = NULL;
	libexe_coff_optional_header_t *coff_optional_header = NULL;
	uint8_t data[ sizeof( exe_coff_optional_header_t ) + sizeof( exe_coff_optional_header_pe32_t ) + 17 * 8 ];
	size_t number_of_entries_offset       = sizeof( exe_coff_optional_header_t ) + ( sizeof( exe_coff_optional_header_pe32_t ) - 4 );
	size_t data_directories_offset        = sizeof( exe_coff_optional_header_t ) + sizeof( exe_coff_optional_header_pe32_t );
	/* The PE32+ optional header does not contain a data base offset field
	 * and the fields of the PE32+ optional header are located 4 bytes
	 * earlier than those of the PE32 optional header.
	 */
	size_t number_of_entries_offset_pe32_plus = sizeof( exe_coff_optional_header_t ) - sizeof( uint32_t ) + ( sizeof( exe_coff_optional_header_pe32_plus_t ) - 4 );
	size_t data_directories_offset_pe32_plus = sizeof( exe_coff_optional_header_t ) - sizeof( uint32_t ) + sizeof( exe_coff_optional_header_pe32_plus_t );
	int result                            = 0;

	memset(
	 data,
	 0,
	 sizeof( data ) );

	/* Test error cases
	 */
	result = libexe_coff_optional_header_read_data(
	          NULL,
	          data,
	          sizeof( data ),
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

	result = libexe_coff_optional_header_read_data(
	          (libexe_coff_optional_header_t *) 0x12345678UL,
	          NULL,
	          sizeof( data ),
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

	result = libexe_coff_optional_header_read_data(
	          (libexe_coff_optional_header_t *) 0x12345678UL,
	          data,
	          sizeof( exe_coff_optional_header_t ) - 1,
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
	result = libexe_coff_optional_header_initialize(
	          &coff_optional_header,
	          &error );

	EXE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EXE_TEST_ASSERT_IS_NOT_NULL(
	 "coff_optional_header",
	 coff_optional_header );

	EXE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error case with invalid signature
	 */
	result = libexe_coff_optional_header_read_data(
	          coff_optional_header,
	          data,
	          sizeof( data ),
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
	data[ 0 ] = (uint8_t) 0x0b;
	data[ 1 ] = (uint8_t) 0x01;

	/* Data directory 0: export table
	 */
	data[ data_directories_offset + 0 ] = (uint8_t) 0x78;
	data[ data_directories_offset + 1 ] = (uint8_t) 0x56;
	data[ data_directories_offset + 2 ] = (uint8_t) 0x34;
	data[ data_directories_offset + 3 ] = (uint8_t) 0x12;

	data[ data_directories_offset + 4 ] = (uint8_t) 0x00;
	data[ data_directories_offset + 5 ] = (uint8_t) 0x10;
	data[ data_directories_offset + 6 ] = (uint8_t) 0x00;
	data[ data_directories_offset + 7 ] = (uint8_t) 0x00;

	/* Data directory 1: import table
	 */
	data[ data_directories_offset + 8 ]  = (uint8_t) 0x21;
	data[ data_directories_offset + 9 ]  = (uint8_t) 0x43;
	data[ data_directories_offset + 10 ] = (uint8_t) 0x65;
	data[ data_directories_offset + 11 ] = (uint8_t) 0x87;

	data[ data_directories_offset + 12 ] = (uint8_t) 0x00;
	data[ data_directories_offset + 13 ] = (uint8_t) 0x00;
	data[ data_directories_offset + 14 ] = (uint8_t) 0x02;
	data[ data_directories_offset + 15 ] = (uint8_t) 0x00;

	data[ number_of_entries_offset + 0 ] = (uint8_t) 0x02;
	data[ number_of_entries_offset + 1 ] = (uint8_t) 0x00;
	data[ number_of_entries_offset + 2 ] = (uint8_t) 0x00;
	data[ number_of_entries_offset + 3 ] = (uint8_t) 0x00;

	result = libexe_coff_optional_header_read_data(
	          coff_optional_header,
	          data,
	          sizeof( data ),
	          &error );

	EXE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EXE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EXE_TEST_ASSERT_EQUAL_UINT32(
	 "data_directories[ EXPORT_TABLE ].virtual_address",
	 coff_optional_header->data_directories[ LIBEXE_DATA_DIRECTORY_EXPORT_TABLE ].virtual_address,
	 0x12345678 );

	EXE_TEST_ASSERT_EQUAL_UINT32(
	 "data_directories[ EXPORT_TABLE ].size",
	 coff_optional_header->data_directories[ LIBEXE_DATA_DIRECTORY_EXPORT_TABLE ].size,
	 0x1000 );

	EXE_TEST_ASSERT_EQUAL_UINT32(
	 "data_directories[ IMPORT_TABLE ].virtual_address",
	 coff_optional_header->data_directories[ LIBEXE_DATA_DIRECTORY_IMPORT_TABLE ].virtual_address,
	 0x87654321 );

	EXE_TEST_ASSERT_EQUAL_UINT32(
	 "data_directories[ IMPORT_TABLE ].size",
	 coff_optional_header->data_directories[ LIBEXE_DATA_DIRECTORY_IMPORT_TABLE ].size,
	 0x20000 );

	/* Test error case with number of data directory entries out of bounds
	 */
	data[ number_of_entries_offset + 0 ] = (uint8_t) 0x11;

	result = libexe_coff_optional_header_read_data(
	          coff_optional_header,
	          data,
	          sizeof( data ),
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

	/* Test error case with data too small to hold the data directory entries
	 */
	data[ number_of_entries_offset + 0 ] = (uint8_t) 0x02;

	result = libexe_coff_optional_header_read_data(
	          coff_optional_header,
	          data,
	          data_directories_offset + 8,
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

	/* Test error case with data too small to hold the PE32 optional header
	 */
	data[ 0 ] = (uint8_t) 0x0b;
	data[ 1 ] = (uint8_t) 0x01;

	result = libexe_coff_optional_header_read_data(
	          coff_optional_header,
	          data,
	          sizeof( exe_coff_optional_header_t ) + 4,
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

	/* Test error case with data too small to hold the PE32+ optional header
	 */
	data[ 0 ] = (uint8_t) 0x0b;
	data[ 1 ] = (uint8_t) 0x02;

	result = libexe_coff_optional_header_read_data(
	          coff_optional_header,
	          data,
	          sizeof( exe_coff_optional_header_t ) + 4,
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

	/* Test regular case with the PE32+ signature
	 */
	data[ number_of_entries_offset_pe32_plus + 0 ] = (uint8_t) 0x02;
	data[ number_of_entries_offset_pe32_plus + 1 ] = (uint8_t) 0x00;
	data[ number_of_entries_offset_pe32_plus + 2 ] = (uint8_t) 0x00;
	data[ number_of_entries_offset_pe32_plus + 3 ] = (uint8_t) 0x00;

	/* Data directory 0: export table
	 */
	data[ data_directories_offset_pe32_plus + 0 ] = (uint8_t) 0x78;
	data[ data_directories_offset_pe32_plus + 1 ] = (uint8_t) 0x56;
	data[ data_directories_offset_pe32_plus + 2 ] = (uint8_t) 0x34;
	data[ data_directories_offset_pe32_plus + 3 ] = (uint8_t) 0x12;

	data[ data_directories_offset_pe32_plus + 4 ] = (uint8_t) 0x00;
	data[ data_directories_offset_pe32_plus + 5 ] = (uint8_t) 0x10;
	data[ data_directories_offset_pe32_plus + 6 ] = (uint8_t) 0x00;
	data[ data_directories_offset_pe32_plus + 7 ] = (uint8_t) 0x00;

	/* Data directory 1: import table
	 */
	data[ data_directories_offset_pe32_plus + 8 ]  = (uint8_t) 0x21;
	data[ data_directories_offset_pe32_plus + 9 ]  = (uint8_t) 0x43;
	data[ data_directories_offset_pe32_plus + 10 ] = (uint8_t) 0x65;
	data[ data_directories_offset_pe32_plus + 11 ] = (uint8_t) 0x87;

	data[ data_directories_offset_pe32_plus + 12 ] = (uint8_t) 0x00;
	data[ data_directories_offset_pe32_plus + 13 ] = (uint8_t) 0x00;
	data[ data_directories_offset_pe32_plus + 14 ] = (uint8_t) 0x02;
	data[ data_directories_offset_pe32_plus + 15 ] = (uint8_t) 0x00;

	result = libexe_coff_optional_header_read_data(
	          coff_optional_header,
	          data,
	          sizeof( data ),
	          &error );

	EXE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EXE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EXE_TEST_ASSERT_EQUAL_UINT32(
	 "data_directories[ EXPORT_TABLE ].virtual_address",
	 coff_optional_header->data_directories[ LIBEXE_DATA_DIRECTORY_EXPORT_TABLE ].virtual_address,
	 0x12345678 );

	EXE_TEST_ASSERT_EQUAL_UINT32(
	 "data_directories[ EXPORT_TABLE ].size",
	 coff_optional_header->data_directories[ LIBEXE_DATA_DIRECTORY_EXPORT_TABLE ].size,
	 0x1000 );

	EXE_TEST_ASSERT_EQUAL_UINT32(
	 "data_directories[ IMPORT_TABLE ].virtual_address",
	 coff_optional_header->data_directories[ LIBEXE_DATA_DIRECTORY_IMPORT_TABLE ].virtual_address,
	 0x87654321 );

	EXE_TEST_ASSERT_EQUAL_UINT32(
	 "data_directories[ IMPORT_TABLE ].size",
	 coff_optional_header->data_directories[ LIBEXE_DATA_DIRECTORY_IMPORT_TABLE ].size,
	 0x20000 );

	/* Clean up
	 */
	result = libexe_coff_optional_header_free(
	          &coff_optional_header,
	          &error );

	EXE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EXE_TEST_ASSERT_IS_NULL(
	 "coff_optional_header",
	 coff_optional_header );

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
	if( coff_optional_header != NULL )
	{
		libexe_coff_optional_header_free(
		 &coff_optional_header,
		 NULL );
	}
	return( 0 );
}

/* Tests the libexe_coff_optional_header_read_file_io_handle function
 * Returns 1 if successful or 0 if not
 */
int exe_test_coff_optional_header_read_file_io_handle(
     void )
{
	libcerror_error_t *error                            = NULL;
	libbfio_handle_t *file_io_handle                    = NULL;
	libexe_coff_optional_header_t *coff_optional_header = NULL;
	uint8_t data[ sizeof( exe_coff_optional_header_t ) + sizeof( exe_coff_optional_header_pe32_t ) ];
	int result                                          = 0;

	memset(
	 data,
	 0,
	 sizeof( data ) );

	/* Test error cases
	 */
	result = libexe_coff_optional_header_read_file_io_handle(
	          NULL,
	          NULL,
	          0,
	          (uint16_t) 0,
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
	result = libexe_coff_optional_header_initialize(
	          &coff_optional_header,
	          &error );

	EXE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EXE_TEST_ASSERT_IS_NOT_NULL(
	 "coff_optional_header",
	 coff_optional_header );

	EXE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error case with invalid file IO handle
	 */
	result = libexe_coff_optional_header_read_file_io_handle(
	          coff_optional_header,
	          NULL,
	          0,
	          (uint16_t) 0,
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
	data[ 0 ] = (uint8_t) 0x0b;
	data[ 1 ] = (uint8_t) 0x01;

	result = libbfio_memory_range_initialize(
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

	result = libbfio_memory_range_set(
	          file_io_handle,
	          data,
	          sizeof( data ),
	          &error );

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

	/* Test error case with an invalid header and a valid file IO handle
	 */
	result = libexe_coff_optional_header_read_file_io_handle(
	          NULL,
	          file_io_handle,
	          (off64_t) 0,
	          (uint16_t) sizeof( data ),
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

	result = libexe_coff_optional_header_read_file_io_handle(
	          coff_optional_header,
	          file_io_handle,
	          (off64_t) 0,
	          (uint16_t) sizeof( data ),
	          &error );

	EXE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EXE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error case with file offset beyond the end of the file
	 */
	result = libexe_coff_optional_header_read_file_io_handle(
	          coff_optional_header,
	          file_io_handle,
	          (off64_t) sizeof( data ),
	          (uint16_t) sizeof( data ),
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

	/* Clean up
	 */
	result = libexe_coff_optional_header_free(
	          &coff_optional_header,
	          &error );

	EXE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EXE_TEST_ASSERT_IS_NULL(
	 "coff_optional_header",
	 coff_optional_header );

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
	if( coff_optional_header != NULL )
	{
		libexe_coff_optional_header_free(
		 &coff_optional_header,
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

#if defined( __GNUC__ ) && !defined( LIBEXE_DLL_IMPORT )

	EXE_TEST_RUN(
	 "libexe_coff_optional_header_initialize",
	 exe_test_coff_optional_header_initialize );

	EXE_TEST_RUN(
	 "libexe_coff_optional_header_free",
	 exe_test_coff_optional_header_free );

	EXE_TEST_RUN(
	 "libexe_coff_optional_header_read_data",
	 exe_test_coff_optional_header_read_data );

	EXE_TEST_RUN(
	 "libexe_coff_optional_header_read_file_io_handle",
	 exe_test_coff_optional_header_read_file_io_handle );

#endif /* defined( __GNUC__ ) && !defined( LIBEXE_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBEXE_DLL_IMPORT )

on_error:
	return( EXIT_FAILURE );

#endif /* defined( __GNUC__ ) && !defined( LIBEXE_DLL_IMPORT ) */
}

