/*
 * Library xml_tag type test program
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
#include "phdi_test_libphdi.h"
#include "phdi_test_macros.h"
#include "phdi_test_memory.h"
#include "phdi_test_unused.h"

#include "../libphdi/libphdi_xml_tag.h"

#if defined( __GNUC__ ) && !defined( LIBPHDI_DLL_IMPORT )

/* Tests the libphdi_xml_tag_initialize function
 * Returns 1 if successful or 0 if not
 */
int phdi_test_xml_tag_initialize(
     void )
{
	libcerror_error_t *error        = NULL;
	libphdi_xml_tag_t *tag          = NULL;
	int result                      = 0;

#if defined( HAVE_PHDI_TEST_MEMORY )
	int number_of_malloc_fail_tests = 4;
	int number_of_memcpy_fail_tests = 1;
	int number_of_memset_fail_tests = 1;
	int test_number                 = 0;
#endif

	/* Test regular cases
	 */
	result = libphdi_xml_tag_initialize(
	          &tag,
	          (uint8_t *) "tag",
	          3,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_IS_NOT_NULL(
	 "tag",
	 tag );

	PHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libphdi_xml_tag_free(
	          &tag,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_IS_NULL(
	 "tag",
	 tag );

	PHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libphdi_xml_tag_initialize(
	          NULL,
	          (uint8_t *) "tag",
	          3,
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

	tag = (libphdi_xml_tag_t *) 0x12345678UL;

	result = libphdi_xml_tag_initialize(
	          &tag,
	          (uint8_t *) "tag",
	          3,
	          &error );

	tag = NULL;

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	PHDI_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libphdi_xml_tag_initialize(
	          &tag,
	          NULL,
	          3,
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

	result = libphdi_xml_tag_initialize(
	          &tag,
	          (uint8_t *) "tag",
	          0,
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

	result = libphdi_xml_tag_initialize(
	          &tag,
	          (uint8_t *) "tag",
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
		/* Test libphdi_xml_tag_initialize with malloc failing
		 */
		phdi_test_malloc_attempts_before_fail = test_number;

		result = libphdi_xml_tag_initialize(
		          &tag,
		          (uint8_t *) "tag",
		          3,
		          &error );

		if( phdi_test_malloc_attempts_before_fail != -1 )
		{
			phdi_test_malloc_attempts_before_fail = -1;

			if( tag != NULL )
			{
				libphdi_xml_tag_free(
				 &tag,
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
			 "tag",
			 tag );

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
		/* Test libphdi_xml_tag_initialize with memset failing
		 */
		phdi_test_memset_attempts_before_fail = test_number;

		result = libphdi_xml_tag_initialize(
		          &tag,
		          (uint8_t *) "tag",
		          3,
		          &error );

		if( phdi_test_memset_attempts_before_fail != -1 )
		{
			phdi_test_memset_attempts_before_fail = -1;

			if( tag != NULL )
			{
				libphdi_xml_tag_free(
				 &tag,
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
			 "tag",
			 tag );

			PHDI_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
	for( test_number = 0;
	     test_number < number_of_memcpy_fail_tests;
	     test_number++ )
	{
		/* Test libphdi_xml_tag_initialize with memcpy failing
		 */
		phdi_test_memcpy_attempts_before_fail = test_number;

		result = libphdi_xml_tag_initialize(
		          &tag,
		          (uint8_t *) "tag",
		          3,
		          &error );

		if( phdi_test_memcpy_attempts_before_fail != -1 )
		{
			phdi_test_memcpy_attempts_before_fail = -1;

			if( tag != NULL )
			{
				libphdi_xml_tag_free(
				 &tag,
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
			 "tag",
			 tag );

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
	if( tag != NULL )
	{
		libphdi_xml_tag_free(
		 &tag,
		 NULL );
	}
	return( 0 );
}

/* Tests the libphdi_xml_tag_free function
 * Returns 1 if successful or 0 if not
 */
int phdi_test_xml_tag_free(
     void )
{
	libcerror_error_t *error = NULL;
	libphdi_xml_tag_t *tag   = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = libphdi_xml_tag_free(
	          &tag,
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
	result = libphdi_xml_tag_free(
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

/* Tests the libphdi_xml_tag_compare_name function
 * Returns 1 if successful or 0 if not
 */
int phdi_test_xml_tag_compare_name(
     void )
{
	libcerror_error_t *error = NULL;
	libphdi_xml_tag_t *tag   = NULL;
	int result               = 0;

	/* Initialize test
	 */
	result = libphdi_xml_tag_initialize(
	          &tag,
	          (uint8_t *) "tag",
	          3,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_IS_NOT_NULL(
	 "tag",
	 tag );

	PHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libphdi_xml_tag_compare_name(
	          tag,
	          (uint8_t *) "tag",
	          3,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libphdi_xml_tag_compare_name(
	          tag,
	          (uint8_t *) "other",
	          5,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	PHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libphdi_xml_tag_compare_name(
	          tag,
	          (uint8_t *) "foo",
	          3,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	PHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libphdi_xml_tag_compare_name(
	          NULL,
	          (uint8_t *) "tag",
	          3,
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

	result = libphdi_xml_tag_compare_name(
	          tag,
	          NULL,
	          3,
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

	result = libphdi_xml_tag_compare_name(
	          tag,
	          (uint8_t *) "tag",
	          (size_t) SSIZE_MAX,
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
	result = libphdi_xml_tag_free(
	          &tag,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_IS_NULL(
	 "tag",
	 tag );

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
	if( tag != NULL )
	{
		libphdi_xml_tag_free(
		 &tag,
		 NULL );
	}
	return( 0 );
}

/* Tests the libphdi_xml_tag_set_value function
 * Returns 1 if successful or 0 if not
 */
int phdi_test_xml_tag_set_value(
     void )
{
	libcerror_error_t *error = NULL;
	libphdi_xml_tag_t *tag   = NULL;
	int result               = 0;

	/* Initialize test
	 */
	result = libphdi_xml_tag_initialize(
	          &tag,
	          (uint8_t *) "tag",
	          3,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_IS_NOT_NULL(
	 "tag",
	 tag );

	PHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libphdi_xml_tag_set_value(
	          tag,
	          (uint8_t *) "value",
	          5,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libphdi_xml_tag_set_value(
	          tag,
	          (uint8_t *) "new_value",
	          9,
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
	result = libphdi_xml_tag_set_value(
	          NULL,
	          (uint8_t *) "value",
	          5,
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

	result = libphdi_xml_tag_set_value(
	          tag,
	          NULL,
	          5,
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

	result = libphdi_xml_tag_set_value(
	          tag,
	          (uint8_t *) "value",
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

	/* Test libphdi_xml_tag_set_value with malloc failing
	 */
	phdi_test_malloc_attempts_before_fail = 0;

	result = libphdi_xml_tag_set_value(
	          tag,
	          (uint8_t *) "value",
	          5,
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
	/* Test libphdi_xml_tag_set_value with memcpy failing
	 */
	phdi_test_memcpy_attempts_before_fail = 0;

	result = libphdi_xml_tag_set_value(
	          tag,
	          (uint8_t *) "value",
	          5,
	          &error );

	if( phdi_test_memcpy_attempts_before_fail != -1 )
	{
		phdi_test_memcpy_attempts_before_fail = -1;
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
#endif /* defined( HAVE_PHDI_TEST_MEMORY ) */

	/* Clean up
	 */
	result = libphdi_xml_tag_free(
	          &tag,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_IS_NULL(
	 "tag",
	 tag );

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
	if( tag != NULL )
	{
		libphdi_xml_tag_free(
		 &tag,
		 NULL );
	}
	return( 0 );
}

/* Tests the libphdi_xml_tag_append_attribute function
 * Returns 1 if successful or 0 if not
 */
int phdi_test_xml_tag_append_attribute(
     void )
{
	libcerror_error_t *error = NULL;
	libphdi_xml_tag_t *tag   = NULL;
	int result               = 0;

	/* Initialize test
	 */
	result = libphdi_xml_tag_initialize(
	          &tag,
	          (uint8_t *) "tag",
	          3,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_IS_NOT_NULL(
	 "tag",
	 tag );

	PHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libphdi_xml_tag_append_attribute(
	          tag,
	          (uint8_t *) "name",
	          4,
	          (uint8_t *) "value",
	          5,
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
	result = libphdi_xml_tag_append_attribute(
	          NULL,
	          (uint8_t *) "name",
	          4,
	          (uint8_t *) "value",
	          5,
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

	result = libphdi_xml_tag_append_attribute(
	          tag,
	          NULL,
	          4,
	          (uint8_t *) "value",
	          5,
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

	/* Test libphdi_xml_tag_append_attribute with malloc failing in array append
	 */
	phdi_test_malloc_attempts_before_fail = 3;

	result = libphdi_xml_tag_append_attribute(
	          tag,
	          (uint8_t *) "name2",
	          5,
	          (uint8_t *) "value2",
	          6,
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
#endif /* defined( HAVE_PHDI_TEST_MEMORY ) */

	/* Clean up
	 */
	result = libphdi_xml_tag_free(
	          &tag,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_IS_NULL(
	 "tag",
	 tag );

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
	if( tag != NULL )
	{
		libphdi_xml_tag_free(
		 &tag,
		 NULL );
	}
	return( 0 );
}

/* Tests the libphdi_xml_tag_append_element function
 * Returns 1 if successful or 0 if not
 */
int phdi_test_xml_tag_append_element(
     void )
{
	libcerror_error_t *error       = NULL;
	libphdi_xml_tag_t *element_tag = NULL;
	libphdi_xml_tag_t *tag         = NULL;
	int result                     = 0;

	/* Initialize test
	 */
	result = libphdi_xml_tag_initialize(
	          &tag,
	          (uint8_t *) "parent",
	          6,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_IS_NOT_NULL(
	 "tag",
	 tag );

	PHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libphdi_xml_tag_initialize(
	          &element_tag,
	          (uint8_t *) "child",
	          5,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_IS_NOT_NULL(
	 "element_tag",
	 element_tag );

	PHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libphdi_xml_tag_append_element(
	          tag,
	          element_tag,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	element_tag = NULL;

	/* Test error cases
	 */
	result = libphdi_xml_tag_append_element(
	          NULL,
	          tag,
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

	result = libphdi_xml_tag_append_element(
	          tag,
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

	/* Clean up
	 */
	result = libphdi_xml_tag_free(
	          &tag,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_IS_NULL(
	 "tag",
	 tag );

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
	if( element_tag != NULL )
	{
		libphdi_xml_tag_free(
		 &element_tag,
		 NULL );
	}
	if( tag != NULL )
	{
		libphdi_xml_tag_free(
		 &tag,
		 NULL );
	}
	return( 0 );
}

/* Tests the libphdi_xml_tag_get_number_of_elements function
 * Returns 1 if successful or 0 if not
 */
int phdi_test_xml_tag_get_number_of_elements(
     void )
{
	libcerror_error_t *error       = NULL;
	libphdi_xml_tag_t *element_tag = NULL;
	libphdi_xml_tag_t *tag         = NULL;
	int number_of_elements         = 0;
	int result                     = 0;

	/* Initialize test
	 */
	result = libphdi_xml_tag_initialize(
	          &tag,
	          (uint8_t *) "parent",
	          6,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_IS_NOT_NULL(
	 "tag",
	 tag );

	PHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libphdi_xml_tag_initialize(
	          &element_tag,
	          (uint8_t *) "child",
	          5,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_IS_NOT_NULL(
	 "element_tag",
	 element_tag );

	PHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libphdi_xml_tag_append_element(
	          tag,
	          element_tag,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	element_tag = NULL;

	/* Test regular cases
	 */
	result = libphdi_xml_tag_get_number_of_elements(
	          tag,
	          &number_of_elements,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "number_of_elements",
	 number_of_elements,
	 1 );

	PHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libphdi_xml_tag_get_number_of_elements(
	          NULL,
	          &number_of_elements,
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

	result = libphdi_xml_tag_get_number_of_elements(
	          tag,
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

	/* Clean up
	 */
	result = libphdi_xml_tag_free(
	          &tag,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_IS_NULL(
	 "tag",
	 tag );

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
	if( element_tag != NULL )
	{
		libphdi_xml_tag_free(
		 &element_tag,
		 NULL );
	}
	if( tag != NULL )
	{
		libphdi_xml_tag_free(
		 &tag,
		 NULL );
	}
	return( 0 );
}

/* Tests the libphdi_xml_tag_get_element function
 * Returns 1 if successful or 0 if not
 */
int phdi_test_xml_tag_get_element(
     void )
{
	libcerror_error_t *error       = NULL;
	libphdi_xml_tag_t *element_tag = NULL;
	libphdi_xml_tag_t *tag         = NULL;
	int result                     = 0;

	/* Initialize test
	 */
	result = libphdi_xml_tag_initialize(
	          &tag,
	          (uint8_t *) "parent",
	          6,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_IS_NOT_NULL(
	 "tag",
	 tag );

	PHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libphdi_xml_tag_initialize(
	          &element_tag,
	          (uint8_t *) "child",
	          5,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_IS_NOT_NULL(
	 "element_tag",
	 element_tag );

	PHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libphdi_xml_tag_append_element(
	          tag,
	          element_tag,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	element_tag = NULL;

	/* Test regular cases
	 */
	result = libphdi_xml_tag_get_element(
	          tag,
	          0,
	          &element_tag,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_IS_NOT_NULL(
	 "element_tag",
	 element_tag );

	PHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libphdi_xml_tag_get_element(
	          NULL,
	          0,
	          &element_tag,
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

	result = libphdi_xml_tag_get_element(
	          tag,
	          -1,
	          &element_tag,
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

	result = libphdi_xml_tag_get_element(
	          tag,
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

	/* Clean up
	 */
	result = libphdi_xml_tag_free(
	          &tag,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_IS_NULL(
	 "tag",
	 tag );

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
	if( tag != NULL )
	{
		libphdi_xml_tag_free(
		 &tag,
		 NULL );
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
	 "libphdi_xml_tag_initialize",
	 phdi_test_xml_tag_initialize );

	PHDI_TEST_RUN(
	 "libphdi_xml_tag_free",
	 phdi_test_xml_tag_free );

	PHDI_TEST_RUN(
	 "libphdi_xml_tag_compare_name",
	 phdi_test_xml_tag_compare_name );

	PHDI_TEST_RUN(
	 "libphdi_xml_tag_set_value",
	 phdi_test_xml_tag_set_value );

	PHDI_TEST_RUN(
	 "libphdi_xml_tag_append_attribute",
	 phdi_test_xml_tag_append_attribute );

	PHDI_TEST_RUN(
	 "libphdi_xml_tag_append_element",
	 phdi_test_xml_tag_append_element );

	PHDI_TEST_RUN(
	 "libphdi_xml_tag_get_number_of_elements",
	 phdi_test_xml_tag_get_number_of_elements );

	PHDI_TEST_RUN(
	 "libphdi_xml_tag_get_element",
	 phdi_test_xml_tag_get_element );

#endif /* defined( __GNUC__ ) && !defined( LIBPHDI_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBPHDI_DLL_IMPORT )
on_error:
	return( EXIT_FAILURE );
#endif
}
