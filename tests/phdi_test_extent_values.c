/*
 * Library extent_values type test program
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

#include "phdi_test_libcdata.h"
#include "phdi_test_libcerror.h"
#include "phdi_test_libphdi.h"
#include "phdi_test_macros.h"
#include "phdi_test_memory.h"
#include "phdi_test_unused.h"

#include "../libphdi/libphdi_definitions.h"
#include "../libphdi/libphdi_extent_values.h"
#include "../libphdi/libphdi_image_values.h"

#if defined( __GNUC__ ) && !defined( LIBPHDI_DLL_IMPORT )

/* Tests the libphdi_extent_values_initialize function
 * Returns 1 if successful or 0 if not
 */
int phdi_test_extent_values_initialize(
     void )
{
	libcerror_error_t *error               = NULL;
	libphdi_extent_values_t *extent_values = NULL;
	int result                             = 0;

#if defined( HAVE_PHDI_TEST_MEMORY )
	int number_of_malloc_fail_tests        = 2;
	int number_of_memset_fail_tests        = 1;
	int test_number                        = 0;
#endif

	/* Test regular cases
	 */
	result = libphdi_extent_values_initialize(
	          &extent_values,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_IS_NOT_NULL(
	 "extent_values",
	 extent_values );

	PHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libphdi_extent_values_free(
	          &extent_values,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_IS_NULL(
	 "extent_values",
	 extent_values );

	PHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libphdi_extent_values_initialize(
	          NULL,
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

	extent_values = (libphdi_extent_values_t *) 0x12345678UL;

	result = libphdi_extent_values_initialize(
	          &extent_values,
	          &error );

	extent_values = NULL;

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
		/* Test libphdi_extent_values_initialize with malloc failing
		 */
		phdi_test_malloc_attempts_before_fail = test_number;

		result = libphdi_extent_values_initialize(
		          &extent_values,
		          &error );

		if( phdi_test_malloc_attempts_before_fail != -1 )
		{
			phdi_test_malloc_attempts_before_fail = -1;

			if( extent_values != NULL )
			{
				libphdi_extent_values_free(
				 &extent_values,
				 NULL );
			}
		}
		else
		{
			PHDI_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			PHDI_TEST_ASSERT_IS_NULL(
			 "extent_values",
			 extent_values );

			PHDI_TEST_ASSERT_IS_NOT_NULL(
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
		/* Test libphdi_extent_values_initialize with memset failing
		 */
		phdi_test_memset_attempts_before_fail = test_number;

		result = libphdi_extent_values_initialize(
		          &extent_values,
		          &error );

		if( phdi_test_memset_attempts_before_fail != -1 )
		{
			phdi_test_memset_attempts_before_fail = -1;

			if( extent_values != NULL )
			{
				libphdi_extent_values_free(
				 &extent_values,
				 NULL );
			}
		}
		else
		{
			PHDI_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			PHDI_TEST_ASSERT_IS_NULL(
			 "extent_values",
			 extent_values );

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
	if( extent_values != NULL )
	{
		libphdi_extent_values_free(
		 &extent_values,
		 NULL );
	}
	return( 0 );
}

/* Tests the libphdi_extent_values_free function
 * Returns 1 if successful or 0 if not
 */
int phdi_test_extent_values_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libphdi_extent_values_free(
	          NULL,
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libphdi_extent_values_set_range function
 * Returns 1 if successful or 0 if not
 */
int phdi_test_extent_values_set_range(
     void )
{
	libcerror_error_t *error               = NULL;
	libphdi_extent_values_t *extent_values = NULL;
	int result                             = 0;

	/* Initialize test
	 */
	result = libphdi_extent_values_initialize(
	          &extent_values,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_IS_NOT_NULL(
	 "extent_values",
	 extent_values );

	PHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libphdi_extent_values_set_range(
	          extent_values,
	          0,
	          1024,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libphdi_extent_values_set_range(
	          NULL,
	          0,
	          1024,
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

	result = libphdi_extent_values_set_range(
	          extent_values,
	          -1,
	          1024,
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

	result = libphdi_extent_values_set_range(
	          extent_values,
	          1024,
	          1024,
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

	result = libphdi_extent_values_set_range(
	          extent_values,
	          1024,
	          512,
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

	/* Clean up
	 */
	result = libphdi_extent_values_free(
	          &extent_values,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_IS_NULL(
	 "extent_values",
	 extent_values );

	PHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( extent_values != NULL )
	{
		libphdi_extent_values_free(
		 &extent_values,
		 NULL );
	}
	return( 0 );
}

/* Tests the libphdi_extent_values_get_type function
 * Returns 1 if successful or 0 if not
 */
int phdi_test_extent_values_get_type(
     libphdi_extent_values_t *extent_values )
{
	libcerror_error_t *error                      = NULL;
	libphdi_extent_values_t *empty_extent_values  = NULL;
	int result                                    = 0;
	int type                                      = 0;

	/* Test regular cases
	 */
	result = libphdi_extent_values_get_type(
	          extent_values,
	          &type,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "type",
	 type,
	 LIBPHDI_IMAGE_TYPE_COMPRESSED );

	PHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libphdi_extent_values_get_type(
	          NULL,
	          &type,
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

	result = libphdi_extent_values_get_type(
	          extent_values,
	          NULL,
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

	/* Test with empty image values array
	 */
	result = libphdi_extent_values_initialize(
	          &empty_extent_values,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libphdi_extent_values_get_type(
	          empty_extent_values,
	          &type,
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

	result = libphdi_extent_values_free(
	          &empty_extent_values,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( empty_extent_values != NULL )
	{
		libphdi_extent_values_free(
		 &empty_extent_values,
		 NULL );
	}
	return( 0 );
}

/* Tests the libphdi_extent_values_get_range function
 * Returns 1 if successful or 0 if not
 */
int phdi_test_extent_values_get_range(
     libphdi_extent_values_t *extent_values )
{
	libcerror_error_t *error = NULL;
	size64_t size            = 0;
	off64_t offset           = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = libphdi_extent_values_get_range(
	          extent_values,
	          &offset,
	          &size,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libphdi_extent_values_get_range(
	          NULL,
	          &offset,
	          &size,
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

	result = libphdi_extent_values_get_range(
	          extent_values,
	          NULL,
	          &size,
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

	result = libphdi_extent_values_get_range(
	          extent_values,
	          &offset,
	          NULL,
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libphdi_extent_values_get_utf8_filename_size function
 * Returns 1 if successful or 0 if not
 */
int phdi_test_extent_values_get_utf8_filename_size(
     libphdi_extent_values_t *extent_values )
{
	libcerror_error_t *error                     = NULL;
	libphdi_extent_values_t *empty_extent_values = NULL;
	size_t utf8_filename_size                    = 0;
	int result                                   = 0;

	/* Test regular cases
	 */
	result = libphdi_extent_values_get_utf8_filename_size(
	          extent_values,
	          &utf8_filename_size,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_EQUAL_SIZE(
	 "utf8_filename_size",
	 utf8_filename_size,
	 (size_t) 9 );

	PHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libphdi_extent_values_get_utf8_filename_size(
	          NULL,
	          &utf8_filename_size,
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

	result = libphdi_extent_values_get_utf8_filename_size(
	          extent_values,
	          NULL,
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

	result = libphdi_extent_values_initialize(
	          &empty_extent_values,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libphdi_extent_values_get_utf8_filename_size(
	          empty_extent_values,
	          &utf8_filename_size,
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

	result = libphdi_extent_values_free(
	          &empty_extent_values,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( empty_extent_values != NULL )
	{
		libphdi_extent_values_free(
		 &empty_extent_values,
		 NULL );
	}
	return( 0 );
}

/* Tests the libphdi_extent_values_get_utf8_filename function
 * Returns 1 if successful or 0 if not
 */
int phdi_test_extent_values_get_utf8_filename(
     libphdi_extent_values_t *extent_values )
{
	uint8_t utf8_filename[ 32 ];

	libcerror_error_t *error                     = NULL;
	libphdi_extent_values_t *empty_extent_values = NULL;
	int result                                   = 0;

	/* Test regular cases
	 */
	result = libphdi_extent_values_get_utf8_filename(
	          extent_values,
	          utf8_filename,
	          32,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libphdi_extent_values_get_utf8_filename(
	          NULL,
	          utf8_filename,
	          32,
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

	result = libphdi_extent_values_get_utf8_filename(
	          extent_values,
	          NULL,
	          32,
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

	result = libphdi_extent_values_initialize(
	          &empty_extent_values,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libphdi_extent_values_get_utf8_filename(
	          empty_extent_values,
	          utf8_filename,
	          32,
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

	result = libphdi_extent_values_free(
	          &empty_extent_values,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( empty_extent_values != NULL )
	{
		libphdi_extent_values_free(
		 &empty_extent_values,
		 NULL );
	}
	return( 0 );
}

/* Tests the libphdi_extent_values_get_utf16_filename_size function
 * Returns 1 if successful or 0 if not
 */
int phdi_test_extent_values_get_utf16_filename_size(
     libphdi_extent_values_t *extent_values )
{
	libcerror_error_t *error                     = NULL;
	libphdi_extent_values_t *empty_extent_values = NULL;
	size_t utf16_filename_size                   = 0;
	int result                                   = 0;

	/* Test regular cases
	 */
	result = libphdi_extent_values_get_utf16_filename_size(
	          extent_values,
	          &utf16_filename_size,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_EQUAL_SIZE(
	 "utf16_filename_size",
	 utf16_filename_size,
	 (size_t) 9 );

	PHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libphdi_extent_values_get_utf16_filename_size(
	          NULL,
	          &utf16_filename_size,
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

	result = libphdi_extent_values_get_utf16_filename_size(
	          extent_values,
	          NULL,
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

	result = libphdi_extent_values_initialize(
	          &empty_extent_values,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libphdi_extent_values_get_utf16_filename_size(
	          empty_extent_values,
	          &utf16_filename_size,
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

	result = libphdi_extent_values_free(
	          &empty_extent_values,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( empty_extent_values != NULL )
	{
		libphdi_extent_values_free(
		 &empty_extent_values,
		 NULL );
	}
	return( 0 );
}

/* Tests the libphdi_extent_values_get_utf16_filename function
 * Returns 1 if successful or 0 if not
 */
int phdi_test_extent_values_get_utf16_filename(
     libphdi_extent_values_t *extent_values )
{
	uint16_t utf16_filename[ 32 ];

	libcerror_error_t *error                     = NULL;
	libphdi_extent_values_t *empty_extent_values = NULL;
	int result                                   = 0;

	/* Test regular cases
	 */
	result = libphdi_extent_values_get_utf16_filename(
	          extent_values,
	          utf16_filename,
	          32,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libphdi_extent_values_get_utf16_filename(
	          NULL,
	          utf16_filename,
	          32,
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

	result = libphdi_extent_values_get_utf16_filename(
	          extent_values,
	          NULL,
	          32,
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

	result = libphdi_extent_values_initialize(
	          &empty_extent_values,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libphdi_extent_values_get_utf16_filename(
	          empty_extent_values,
	          utf16_filename,
	          32,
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

	result = libphdi_extent_values_free(
	          &empty_extent_values,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( empty_extent_values != NULL )
	{
		libphdi_extent_values_free(
		 &empty_extent_values,
		 NULL );
	}
	return( 0 );
}

/* Tests the libphdi_extent_values_get_number_of_images function
 * Returns 1 if successful or 0 if not
 */
int phdi_test_extent_values_get_number_of_images(
     libphdi_extent_values_t *extent_values )
{
	libcerror_error_t *error = NULL;
	int number_of_images     = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = libphdi_extent_values_get_number_of_images(
	          extent_values,
	          &number_of_images,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "number_of_images",
	 number_of_images,
	 1 );

	PHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libphdi_extent_values_get_number_of_images(
	          NULL,
	          &number_of_images,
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

	result = libphdi_extent_values_get_number_of_images(
	          extent_values,
	          NULL,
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libphdi_extent_values_get_image_values_by_index function
 * Returns 1 if successful or 0 if not
 */
int phdi_test_extent_values_get_image_values_by_index(
     libphdi_extent_values_t *extent_values )
{
	libcerror_error_t *error             = NULL;
	libphdi_image_values_t *image_values = NULL;
	int result                           = 0;

	/* Test regular cases
	 */
	result = libphdi_extent_values_get_image_values_by_index(
	          extent_values,
	          0,
	          &image_values,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_IS_NOT_NULL(
	 "image_values",
	 image_values );

	PHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libphdi_extent_values_get_image_values_by_index(
	          NULL,
	          0,
	          &image_values,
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

	result = libphdi_extent_values_get_image_values_by_index(
	          extent_values,
	          -1,
	          &image_values,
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

	result = libphdi_extent_values_get_image_values_by_index(
	          extent_values,
	          0,
	          NULL,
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
#if defined( __GNUC__ ) && !defined( LIBPHDI_DLL_IMPORT )

	libcerror_error_t *error               = NULL;
	libphdi_extent_values_t *extent_values = NULL;
	libphdi_image_values_t *image_values   = NULL;
	int entry_index                        = 0;
	int result                             = 0;

#endif /* defined( __GNUC__ ) && !defined( LIBPHDI_DLL_IMPORT ) */

	PHDI_TEST_UNREFERENCED_PARAMETER( argc )
	PHDI_TEST_UNREFERENCED_PARAMETER( argv )

#if defined( __GNUC__ ) && !defined( LIBPHDI_DLL_IMPORT )

	PHDI_TEST_RUN(
	 "libphdi_extent_values_initialize",
	 phdi_test_extent_values_initialize );

	PHDI_TEST_RUN(
	 "libphdi_extent_values_free",
	 phdi_test_extent_values_free );

	PHDI_TEST_RUN(
	 "libphdi_extent_values_set_range",
	 phdi_test_extent_values_set_range );

#if !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 )

	/* Initialize extent_values for tests
	 */
	result = libphdi_extent_values_initialize(
	          &extent_values,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_IS_NOT_NULL(
	 "extent_values",
	 extent_values );

	PHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libphdi_extent_values_set_range(
	          extent_values,
	          0,
	          1024,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libphdi_image_values_initialize(
	          &image_values,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_IS_NOT_NULL(
	 "image_values",
	 image_values );

	PHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	image_values->type = LIBPHDI_IMAGE_TYPE_COMPRESSED;

	result = libphdi_image_values_set_filename(
	          image_values,
	          (uint8_t *) "test.hdd",
	          8,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libcdata_array_append_entry(
	          extent_values->image_values_array,
	          &entry_index,
	          (intptr_t *) image_values,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	image_values = NULL;

	PHDI_TEST_RUN_WITH_ARGS(
	 "libphdi_extent_values_get_type",
	 phdi_test_extent_values_get_type,
	 extent_values );

	PHDI_TEST_RUN_WITH_ARGS(
	 "libphdi_extent_values_get_range",
	 phdi_test_extent_values_get_range,
	 extent_values );

	PHDI_TEST_RUN_WITH_ARGS(
	 "libphdi_extent_values_get_utf8_filename_size",
	 phdi_test_extent_values_get_utf8_filename_size,
	 extent_values );

	PHDI_TEST_RUN_WITH_ARGS(
	 "libphdi_extent_values_get_utf8_filename",
	 phdi_test_extent_values_get_utf8_filename,
	 extent_values );

	PHDI_TEST_RUN_WITH_ARGS(
	 "libphdi_extent_values_get_utf16_filename_size",
	 phdi_test_extent_values_get_utf16_filename_size,
	 extent_values );

	PHDI_TEST_RUN_WITH_ARGS(
	 "libphdi_extent_values_get_utf16_filename",
	 phdi_test_extent_values_get_utf16_filename,
	 extent_values );

	PHDI_TEST_RUN_WITH_ARGS(
	 "libphdi_extent_values_get_number_of_images",
	 phdi_test_extent_values_get_number_of_images,
	 extent_values );

	PHDI_TEST_RUN_WITH_ARGS(
	 "libphdi_extent_values_get_image_values_by_index",
	 phdi_test_extent_values_get_image_values_by_index,
	 extent_values );

	/* Clean up
	 */
	result = libphdi_extent_values_free(
	          &extent_values,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_IS_NULL(
	 "extent_values",
	 extent_values );

	PHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#endif /* !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 ) */
#endif /* defined( __GNUC__ ) && !defined( LIBPHDI_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBPHDI_DLL_IMPORT )

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( image_values != NULL )
	{
		libphdi_image_values_free(
		 &image_values,
		 NULL );
	}
	if( extent_values != NULL )
	{
		libphdi_extent_values_free(
		 &extent_values,
		 NULL );
	}
	return( EXIT_FAILURE );

#endif /* defined( __GNUC__ ) && !defined( LIBPHDI_DLL_IMPORT ) */
}
