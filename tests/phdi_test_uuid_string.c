/*
 * Library UUID string functions test program
 *
 * Copyright (C) 2015-2026, Joachim Metz <joachim.metz@gmail.com>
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

#include "phdi_test_libcerror.h"
#include "phdi_test_libfguid.h"
#include "phdi_test_libphdi.h"
#include "phdi_test_macros.h"
#include "phdi_test_memory.h"
#include "phdi_test_unused.h"

#include "../libphdi/libphdi_uuid_string.h"

#if defined( __GNUC__ ) && !defined( LIBPHDI_DLL_IMPORT )

/* Tests the libphdi_uuid_string_copy_to_byte_stream function
 * Returns 1 if successful or 0 if not
 */
int phdi_test_uuid_string_copy_to_byte_stream(
     void )
{
	uint8_t byte_stream[ 16 ];

	libcerror_error_t *error        = NULL;
	int result                      = 0;

#if defined( HAVE_PHDI_TEST_MEMORY )
	int number_of_malloc_fail_tests = 1;
	int test_number                 = 0;
#endif

	/* Test regular cases
	 */
	result = libphdi_uuid_string_copy_to_byte_stream(
	          (uint8_t *) "{5fbaabe3-6958-40ff-92a7-860e329aab41}",
	          38,
	          byte_stream,
	          16,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	PHDI_TEST_ASSERT_EQUAL_UINT8(
	 "byte_stream[ 0 ]",
	 byte_stream[ 0 ],
	 0x5f );

	PHDI_TEST_ASSERT_EQUAL_UINT8(
	 "byte_stream[ 1 ]",
	 byte_stream[ 1 ],
	 0xba );

	PHDI_TEST_ASSERT_EQUAL_UINT8(
	 "byte_stream[ 2 ]",
	 byte_stream[ 2 ],
	 0xab );

	PHDI_TEST_ASSERT_EQUAL_UINT8(
	 "byte_stream[ 3 ]",
	 byte_stream[ 3 ],
	 0xe3 );

	PHDI_TEST_ASSERT_EQUAL_UINT8(
	 "byte_stream[ 4 ]",
	 byte_stream[ 4 ],
	 0x69 );

	PHDI_TEST_ASSERT_EQUAL_UINT8(
	 "byte_stream[ 5 ]",
	 byte_stream[ 5 ],
	 0x58 );

	PHDI_TEST_ASSERT_EQUAL_UINT8(
	 "byte_stream[ 6 ]",
	 byte_stream[ 6 ],
	 0x40 );

	PHDI_TEST_ASSERT_EQUAL_UINT8(
	 "byte_stream[ 7 ]",
	 byte_stream[ 7 ],
	 0xff );

	PHDI_TEST_ASSERT_EQUAL_UINT8(
	 "byte_stream[ 8 ]",
	 byte_stream[ 8 ],
	 0x92 );

	PHDI_TEST_ASSERT_EQUAL_UINT8(
	 "byte_stream[ 9 ]",
	 byte_stream[ 9 ],
	 0xa7 );

	PHDI_TEST_ASSERT_EQUAL_UINT8(
	 "byte_stream[ 10 ]",
	 byte_stream[ 10 ],
	 0x86 );

	PHDI_TEST_ASSERT_EQUAL_UINT8(
	 "byte_stream[ 11 ]",
	 byte_stream[ 11 ],
	 0x0e );

	PHDI_TEST_ASSERT_EQUAL_UINT8(
	 "byte_stream[ 12 ]",
	 byte_stream[ 12 ],
	 0x32 );

	PHDI_TEST_ASSERT_EQUAL_UINT8(
	 "byte_stream[ 13 ]",
	 byte_stream[ 13 ],
	 0x9a );

	PHDI_TEST_ASSERT_EQUAL_UINT8(
	 "byte_stream[ 14 ]",
	 byte_stream[ 14 ],
	 0xab );

	PHDI_TEST_ASSERT_EQUAL_UINT8(
	 "byte_stream[ 15 ]",
	 byte_stream[ 15 ],
	 0x41 );

	/* Test error cases
	 */
	result = libphdi_uuid_string_copy_to_byte_stream(
	          NULL,
	          0,
	          byte_stream,
	          16,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	PHDI_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libphdi_uuid_string_copy_to_byte_stream(
	          (uint8_t *) "invalid",
	          7,
	          byte_stream,
	          16,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	PHDI_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libphdi_uuid_string_copy_to_byte_stream(
	          (uint8_t *) "{5fbaabe3-6958-40ff-92a7-860e329aab41}",
	          38,
	          NULL,
	          16,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	PHDI_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libphdi_uuid_string_copy_to_byte_stream(
	          (uint8_t *) "{5fbaabe3-6958-40ff-92a7-860e329aab41}",
	          38,
	          byte_stream,
	          8,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	PHDI_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libphdi_uuid_string_copy_to_byte_stream(
	          (uint8_t *) "{5fbaabe3-6958-40ff-92a7-860e329aab41}",
	          38,
	          byte_stream,
	          (size_t) SSIZE_MAX + 1,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	PHDI_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#if defined( HAVE_PHDI_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test libphdi_uuid_string_copy_to_byte_stream with malloc failing
		 */
		phdi_test_malloc_attempts_before_fail = test_number;

		result = libphdi_uuid_string_copy_to_byte_stream(
		          (uint8_t *) "{5fbaabe3-6958-40ff-92a7-860e329aab41}",
		          38,
		          byte_stream,
		          16,
		          &error );

		if( phdi_test_malloc_attempts_before_fail != -1 )
		{
			phdi_test_malloc_attempts_before_fail = -1;
		}
		else
		{
			PHDI_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			PHDI_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( HAVE_PHDI_TEST_MEMORY ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

#endif /* defined( __GNUC__ ) && !defined( LIBPHDI_DLL_IMPORT ) */

/* The main program
 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
int wmain(
     int argc PHDI_TEST_ATTRIBUTE_UNUSED,
     wchar_t * const argv[] PHDI_TEST_ATTRIBUTE_UNUSED )
#else
int main(
     int argc PHDI_TEST_ATTRIBUTE_UNUSED,
     char * const argv[] PHDI_TEST_ATTRIBUTE_UNUSED )
#endif
{
	PHDI_TEST_UNREFERENCED_PARAMETER( argc )
	PHDI_TEST_UNREFERENCED_PARAMETER( argv )

#if defined( __GNUC__ ) && !defined( LIBPHDI_DLL_IMPORT )

	PHDI_TEST_RUN(
	 "libphdi_uuid_string_copy_to_byte_stream",
	 phdi_test_uuid_string_copy_to_byte_stream );

#endif /* defined( __GNUC__ ) && !defined( LIBPHDI_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBPHDI_DLL_IMPORT )
on_error:
	return( EXIT_FAILURE );
#endif
}
