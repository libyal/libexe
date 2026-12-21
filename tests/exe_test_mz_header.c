/*
 * Library mz_header type test program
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

#include "exe_test_libbfio.h"
#include "exe_test_libcerror.h"
#include "exe_test_libexe.h"
#include "exe_test_macros.h"
#include "exe_test_memory.h"
#include "exe_test_unused.h"

#include "../libexe/exe_mz_header.h"
#include "../libexe/libexe_mz_header.h"

#if defined( __GNUC__ ) && !defined( LIBEXE_DLL_IMPORT )

/* Tests the libexe_mz_header_initialize function
 * Returns 1 if successful or 0 if not
 */
int exe_test_mz_header_initialize(
     void )
{
	libcerror_error_t *error        = NULL;
	libexe_mz_header_t *mz_header   = NULL;
	int result                      = 0;

#if defined( HAVE_EXE_TEST_MEMORY )
	int number_of_malloc_fail_tests = 1;
	int number_of_memset_fail_tests = 1;
	int test_number                 = 0;
#endif

	/* Test regular cases
	 */
	result = libexe_mz_header_initialize(
	          &mz_header,
	          &error );

	EXE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EXE_TEST_ASSERT_IS_NOT_NULL(
	 "mz_header",
	 mz_header );

	EXE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libexe_mz_header_free(
	          &mz_header,
	          &error );

	EXE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EXE_TEST_ASSERT_IS_NULL(
	 "mz_header",
	 mz_header );

	EXE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libexe_mz_header_initialize(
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

	mz_header = (libexe_mz_header_t *) 0x12345678UL;

	result = libexe_mz_header_initialize(
	          &mz_header,
	          &error );

	mz_header = NULL;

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
		/* Test libexe_mz_header_initialize with malloc failing
		 */
		exe_test_malloc_attempts_before_fail = test_number;

		result = libexe_mz_header_initialize(
		          &mz_header,
		          &error );

		if( exe_test_malloc_attempts_before_fail != -1 )
		{
			exe_test_malloc_attempts_before_fail = -1;

			if( mz_header != NULL )
			{
				libexe_mz_header_free(
				 &mz_header,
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
			 "mz_header",
			 mz_header );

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
		/* Test libexe_mz_header_initialize with memset failing
		 */
		exe_test_memset_attempts_before_fail = test_number;

		result = libexe_mz_header_initialize(
		          &mz_header,
		          &error );

		if( exe_test_memset_attempts_before_fail != -1 )
		{
			exe_test_memset_attempts_before_fail = -1;

			if( mz_header != NULL )
			{
				libexe_mz_header_free(
				 &mz_header,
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
			 "mz_header",
			 mz_header );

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
	if( mz_header != NULL )
	{
		libexe_mz_header_free(
		 &mz_header,
		 NULL );
	}
	return( 0 );
}

/* Tests the libexe_mz_header_free function
 * Returns 1 if successful or 0 if not
 */
int exe_test_mz_header_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libexe_mz_header_free(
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

/* Tests the libexe_mz_header_read_data function
 * Returns 1 if successful or 0 if not
 */
int exe_test_mz_header_read_data(
     void )
{
	libcerror_error_t *error      = NULL;
	libexe_mz_header_t *mz_header = NULL;
	uint8_t data[ sizeof( exe_mz_header_t ) ];
	int result                    = 0;

	memset(
	 data,
	 0,
	 sizeof( data ) );

	/* Test error cases
	 */
	result = libexe_mz_header_read_data(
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

	result = libexe_mz_header_read_data(
	          (libexe_mz_header_t *) 0x12345678UL,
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

	result = libexe_mz_header_read_data(
	          (libexe_mz_header_t *) 0x12345678UL,
	          data,
	          sizeof( data ) - 1,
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
	result = libexe_mz_header_initialize(
	          &mz_header,
	          &error );

	EXE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EXE_TEST_ASSERT_IS_NOT_NULL(
	 "mz_header",
	 mz_header );

	EXE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error case with invalid signature
	 */
	result = libexe_mz_header_read_data(
	          mz_header,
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
	memset(
	 data,
	 0,
	 sizeof( data ) );

	data[ 0 ] = 'M';
	data[ 1 ] = 'Z';

	/* Test regular case with relocation table offset less than 0x40
	 * in which case the extended header offset is not read
	 */
	data[ 24 ] = (uint8_t) 0x3f;
	data[ 25 ] = (uint8_t) 0x00;

	result = libexe_mz_header_read_data(
	          mz_header,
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
	 "mz_header->extended_header_offset",
	 mz_header->extended_header_offset,
	 0 );

	/* Test regular case with relocation table offset greater than or equal to 0x40
	 * in which case the extended header offset is read
	 */
	data[ 24 ]  = (uint8_t) 0x40;
	data[ 25 ]  = (uint8_t) 0x00;

	data[ 60 ]  = (uint8_t) 0x78;
	data[ 61 ]  = (uint8_t) 0x56;
	data[ 62 ]  = (uint8_t) 0x34;
	data[ 63 ]  = (uint8_t) 0x12;

	result = libexe_mz_header_read_data(
	          mz_header,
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
	 "mz_header->extended_header_offset",
	 mz_header->extended_header_offset,
	 0x12345678 );

	/* Clean up
	 */
	result = libexe_mz_header_free(
	          &mz_header,
	          &error );

	EXE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EXE_TEST_ASSERT_IS_NULL(
	 "mz_header",
	 mz_header );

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
	if( mz_header != NULL )
	{
		libexe_mz_header_free(
		 &mz_header,
		 NULL );
	}
	return( 0 );
}

/* Tests the libexe_mz_header_read_file_io_handle function
 * Returns 1 if successful or 0 if not
 */
int exe_test_mz_header_read_file_io_handle(
     void )
{
	libcerror_error_t *error         = NULL;
	libbfio_handle_t *file_io_handle = NULL;
	libexe_mz_header_t *mz_header    = NULL;
	uint8_t data[ sizeof( exe_mz_header_t ) ];
	int result                       = 0;

	memset(
	 data,
	 0,
	 sizeof( data ) );

	/* Test error cases
	 */
	result = libexe_mz_header_read_file_io_handle(
	          NULL,
	          NULL,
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

	/* Initialize test
	 */
	result = libexe_mz_header_initialize(
	          &mz_header,
	          &error );

	EXE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EXE_TEST_ASSERT_IS_NOT_NULL(
	 "mz_header",
	 mz_header );

	EXE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error case with invalid file IO handle
	 */
	result = libexe_mz_header_read_file_io_handle(
	          mz_header,
	          NULL,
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

	/* Test regular cases
	 */
	data[ 0 ] = 'M';
	data[ 1 ] = 'Z';

	data[ 24 ]  = (uint8_t) 0x40;
	data[ 25 ]  = (uint8_t) 0x00;

	data[ 60 ]  = (uint8_t) 0x78;
	data[ 61 ]  = (uint8_t) 0x56;
	data[ 62 ]  = (uint8_t) 0x34;
	data[ 63 ]  = (uint8_t) 0x12;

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
	result = libexe_mz_header_read_file_io_handle(
	          NULL,
	          file_io_handle,
	          (off64_t) 0,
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

	result = libexe_mz_header_read_file_io_handle(
	          mz_header,
	          file_io_handle,
	          (off64_t) 0,
	          &error );

	EXE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EXE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EXE_TEST_ASSERT_EQUAL_UINT32(
	 "mz_header->extended_header_offset",
	 mz_header->extended_header_offset,
	 0x12345678 );

	/* Test error case with file offset beyond the end of the file
	 */
	result = libexe_mz_header_read_file_io_handle(
	          mz_header,
	          file_io_handle,
	          (off64_t) sizeof( data ),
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
	result = libexe_mz_header_free(
	          &mz_header,
	          &error );

	EXE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EXE_TEST_ASSERT_IS_NULL(
	 "mz_header",
	 mz_header );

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
	if( mz_header != NULL )
	{
		libexe_mz_header_free(
		 &mz_header,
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
	 "libexe_mz_header_initialize",
	 exe_test_mz_header_initialize );

	EXE_TEST_RUN(
	 "libexe_mz_header_free",
	 exe_test_mz_header_free );

	EXE_TEST_RUN(
	 "libexe_mz_header_read_data",
	 exe_test_mz_header_read_data );

	EXE_TEST_RUN(
	 "libexe_mz_header_read_file_io_handle",
	 exe_test_mz_header_read_file_io_handle );

#endif /* defined( __GNUC__ ) && !defined( LIBEXE_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBEXE_DLL_IMPORT )

on_error:
	return( EXIT_FAILURE );

#endif /* defined( __GNUC__ ) && !defined( LIBEXE_DLL_IMPORT ) */
}

