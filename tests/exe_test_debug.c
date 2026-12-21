/*
 * Debug functions test program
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
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "exe_test_libcerror.h"
#include "exe_test_macros.h"
#include "exe_test_unused.h"

#include "../libexe/libexe_debug.h"
#include "../libexe/libexe_libfdatetime.h"

#if defined( HAVE_DEBUG_OUTPUT ) && defined( __GNUC__ ) && !defined( LIBEXE_DLL_IMPORT )

/* Tests the libexe_debug_print_file_characteristic_flags function
 * Returns 1 if successful or 0 if not
 */
int exe_test_debug_print_file_characteristic_flags(
     void )
{
	libexe_debug_print_file_characteristic_flags(
	 0x0000 );

	libexe_debug_print_file_characteristic_flags(
	 0x0001 );

	libexe_debug_print_file_characteristic_flags(
	 0x8000 );

	libexe_debug_print_file_characteristic_flags(
	 0xFFFF );

	return( 1 );
}

/* Tests the libexe_debug_print_dll_characteristic_flags function
 * Returns 1 if successful or 0 if not
 */
int exe_test_debug_print_dll_characteristic_flags(
     void )
{
	libexe_debug_print_dll_characteristic_flags(
	 0x0000 );

	libexe_debug_print_dll_characteristic_flags(
	 0x0800 );

	libexe_debug_print_dll_characteristic_flags(
	 0xFFFF );

	return( 1 );
}

/* Tests the libexe_debug_print_section_characteristic_flags function
 * Returns 1 if successful or 0 if not
 */
int exe_test_debug_print_section_characteristic_flags(
     void )
{
	libexe_debug_print_section_characteristic_flags(
	 0x00000000UL );

	libexe_debug_print_section_characteristic_flags(
	 0x00000001UL );

	libexe_debug_print_section_characteristic_flags(
	 0xFFFFFFFFUL );

	return( 1 );
}

/* Tests the libexe_debug_print_posix_time_value function
 * Returns 1 if successful or 0 if not
 */
int exe_test_debug_print_posix_time_value(
     void )
{
	libcerror_error_t *error  = NULL;
	uint8_t byte_stream[ 4 ]  = { 0x00, 0x00, 0x00, 0x00 };
	int result                = 0;

	/* Test error cases
	 */
	result = libexe_debug_print_posix_time_value(
	          "libexe_debug_print_posix_time_value",
	          "value",
	          NULL,
	          0,
	          LIBFDATETIME_ENDIAN_LITTLE,
	          LIBFDATETIME_POSIX_TIME_VALUE_TYPE_SECONDS_32BIT_SIGNED,
	          LIBFDATETIME_STRING_FORMAT_TYPE_CTIME | LIBFDATETIME_STRING_FORMAT_FLAG_DATE_TIME,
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

	result = libexe_debug_print_posix_time_value(
	          "libexe_debug_print_posix_time_value",
	          "value",
	          byte_stream,
	          1,
	          LIBFDATETIME_ENDIAN_LITTLE,
	          LIBFDATETIME_POSIX_TIME_VALUE_TYPE_SECONDS_32BIT_SIGNED,
	          LIBFDATETIME_STRING_FORMAT_TYPE_CTIME | LIBFDATETIME_STRING_FORMAT_FLAG_DATE_TIME,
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
	result = libexe_debug_print_posix_time_value(
	          "libexe_debug_print_posix_time_value",
	          "value",
	          byte_stream,
	          sizeof( byte_stream ),
	          LIBFDATETIME_ENDIAN_LITTLE,
	          LIBFDATETIME_POSIX_TIME_VALUE_TYPE_SECONDS_32BIT_SIGNED,
	          LIBFDATETIME_STRING_FORMAT_TYPE_CTIME | LIBFDATETIME_STRING_FORMAT_FLAG_DATE_TIME,
	          &error );

	EXE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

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
	return( 0 );
}

/* Tests the libexe_debug_print_read_offsets function
 * Returns 1 if successful or 0 if not
 */
int exe_test_debug_print_read_offsets(
     void )
{
	libcerror_error_t *error  = NULL;
	int result                = 0;

	/* Test error cases
	 */
	result = libexe_debug_print_read_offsets(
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

#endif /* defined( HAVE_DEBUG_OUTPUT ) && defined( __GNUC__ ) && !defined( LIBEXE_DLL_IMPORT ) */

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

#if defined( HAVE_DEBUG_OUTPUT ) && defined( __GNUC__ ) && !defined( LIBEXE_DLL_IMPORT )

	EXE_TEST_RUN(
	 "libexe_debug_print_file_characteristic_flags",
	 exe_test_debug_print_file_characteristic_flags );

	EXE_TEST_RUN(
	 "libexe_debug_print_dll_characteristic_flags",
	 exe_test_debug_print_dll_characteristic_flags );

	EXE_TEST_RUN(
	 "libexe_debug_print_section_characteristic_flags",
	 exe_test_debug_print_section_characteristic_flags );

	EXE_TEST_RUN(
	 "libexe_debug_print_posix_time_value",
	 exe_test_debug_print_posix_time_value );

	EXE_TEST_RUN(
	 "libexe_debug_print_read_offsets",
	 exe_test_debug_print_read_offsets );

#endif /* defined( HAVE_DEBUG_OUTPUT ) && defined( __GNUC__ ) && !defined( LIBEXE_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( HAVE_DEBUG_OUTPUT ) && defined( __GNUC__ ) && !defined( LIBEXE_DLL_IMPORT )

on_error:
	return( EXIT_FAILURE );

#endif /* defined( HAVE_DEBUG_OUTPUT ) && defined( __GNUC__ ) && !defined( LIBEXE_DLL_IMPORT ) */
}
