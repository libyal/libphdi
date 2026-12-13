/*
 * Library extent_table type test program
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
#include <memory.h>
#include <narrow_string.h>
#include <types.h>
#include <wide_string.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "phdi_test_functions.h"
#include "phdi_test_libbfio.h"
#include "phdi_test_libcerror.h"
#include "phdi_test_libcpath.h"
#include "phdi_test_libphdi.h"
#include "phdi_test_macros.h"
#include "phdi_test_memory.h"
#include "phdi_test_unused.h"

#include "../libphdi/libphdi_definitions.h"
#include "../libphdi/libphdi_extent_table.h"
#include "../libphdi/libphdi_image_values.h"
#include "../libphdi/libphdi_io_handle.h"
#include "../libphdi/libphdi_storage_image.h"

#if defined( __GNUC__ ) && !defined( LIBPHDI_DLL_IMPORT )

uint8_t phdi_test_extent_table_sparse_image_data[ 80 ] = {
	'W', 'i', 't', 'h', 'o', 'u', 't', 'F', 'r', 'e', 'e', 'S', 'p', 'a', 'c', 'e',
	0x02, 0x00, 0x00, 0x00, 0x10, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x04, 0x00, 0x00, 0x00,
	0x04, 0x00, 0x00, 0x00, 0x10, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x70, 0x64, 0x32, 0x32,
	0x04, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x04, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x08, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };

/* Tests the libphdi_extent_table_initialize function
 * Returns 1 if successful or 0 if not
 */
int phdi_test_extent_table_initialize(
     void )
{
	libcerror_error_t *error             = NULL;
	libphdi_extent_table_t *extent_table = NULL;
	int result                           = 0;

#if defined( HAVE_PHDI_TEST_MEMORY )
	int number_of_malloc_fail_tests      = 1;
	int number_of_memset_fail_tests      = 1;
	int test_number                      = 0;
#endif

	/* Test regular cases
	 */
	result = libphdi_extent_table_initialize(
	          &extent_table,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_IS_NOT_NULL(
	 "extent_table",
	 extent_table );

	PHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libphdi_extent_table_free(
	          &extent_table,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_IS_NULL(
	 "extent_table",
	 extent_table );

	PHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libphdi_extent_table_initialize(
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

	extent_table = (libphdi_extent_table_t *) 0x12345678UL;

	result = libphdi_extent_table_initialize(
	          &extent_table,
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

	extent_table = NULL;

#if defined( HAVE_PHDI_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test libphdi_extent_table_initialize with malloc failing
		 */
		phdi_test_malloc_attempts_before_fail = test_number;

		result = libphdi_extent_table_initialize(
		          &extent_table,
		          &error );

		if( phdi_test_malloc_attempts_before_fail != -1 )
		{
			phdi_test_malloc_attempts_before_fail = -1;

			if( extent_table != NULL )
			{
				libphdi_extent_table_free(
				 &extent_table,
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
			 "extent_table",
			 extent_table );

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
		/* Test libphdi_extent_table_initialize with memset failing
		 */
		phdi_test_memset_attempts_before_fail = test_number;

		result = libphdi_extent_table_initialize(
		          &extent_table,
		          &error );

		if( phdi_test_memset_attempts_before_fail != -1 )
		{
			phdi_test_memset_attempts_before_fail = -1;

			if( extent_table != NULL )
			{
				libphdi_extent_table_free(
				 &extent_table,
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
			 "extent_table",
			 extent_table );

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
	if( extent_table != NULL )
	{
		libphdi_extent_table_free(
		 &extent_table,
		 NULL );
	}
	return( 0 );
}

/* Tests the libphdi_extent_table_free function
 * Returns 1 if successful or 0 if not
 */
int phdi_test_extent_table_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libphdi_extent_table_free(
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

/* Tests the libphdi_extent_table_clear function
 * Returns 1 if successful or 0 if not
 */
int phdi_test_extent_table_clear(
     void )
{
	libcerror_error_t *error             = NULL;
	libphdi_extent_table_t *extent_table = NULL;
	int result                           = 0;

	/* Initialize test
	 */
	result = libphdi_extent_table_initialize(
	          &extent_table,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_IS_NOT_NULL(
	 "extent_table",
	 extent_table );

	PHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libphdi_extent_table_clear(
	          extent_table,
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
	result = libphdi_extent_table_clear(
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
	result = libphdi_extent_table_free(
	          &extent_table,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_IS_NULL(
	 "extent_table",
	 extent_table );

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
	if( extent_table != NULL )
	{
		libphdi_extent_table_free(
		 &extent_table,
		 NULL );
	}
	return( 0 );
}

/* Tests the libphdi_extent_table_initialize_extents function
 * Returns 1 if successful or 0 if not
 */
int phdi_test_extent_table_initialize_extents(
     void )
{
	libcerror_error_t *error             = NULL;
	libphdi_extent_table_t *extent_table = NULL;
	libphdi_io_handle_t *io_handle       = NULL;
	int result                           = 0;

	/* Initialize test
	 */
	result = libphdi_io_handle_initialize(
	          &io_handle,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libphdi_extent_table_initialize(
	          &extent_table,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test regular cases (fixed)
	 */
	result = libphdi_extent_table_initialize_extents(
	          extent_table,
	          io_handle,
	          LIBPHDI_DISK_TYPE_FIXED,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libphdi_extent_table_clear(
	          extent_table,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test regular cases (expanding)
	 */
	result = libphdi_extent_table_initialize_extents(
	          extent_table,
	          io_handle,
	          LIBPHDI_DISK_TYPE_EXPANDING,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libphdi_extent_table_clear(
	          extent_table,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test error cases
	 */
	result = libphdi_extent_table_initialize_extents(
	          NULL,
	          io_handle,
	          LIBPHDI_DISK_TYPE_EXPANDING,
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

	result = libphdi_extent_table_initialize_extents(
	          extent_table,
	          io_handle,
	          LIBPHDI_DISK_TYPE_UNKNOWN,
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
	result = libphdi_extent_table_free(
	          &extent_table,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libphdi_io_handle_free(
	          &io_handle,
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
	if( extent_table != NULL )
	{
		libphdi_extent_table_free(
		 &extent_table,
		 NULL );
	}
	if( io_handle != NULL )
	{
		libphdi_io_handle_free(
		 &io_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libphdi_extent_table_append_extent and
 * libphdi_extent_table_get_extent_file_at_offset functions
 * Returns 1 if successful or 0 if not
 */
int phdi_test_extent_table_append_and_get_extent(
     void )
{
	libbfio_handle_t *file_io_handle     = NULL;
	libbfio_pool_t *file_io_pool         = NULL;
	libcerror_error_t *error             = NULL;
	libphdi_extent_table_t *extent_table = NULL;
	libphdi_io_handle_t *io_handle       = NULL;
	libphdi_storage_image_t *extent_file = NULL;
	off64_t extent_file_data_offset      = 0;
	int entry_index                      = 0;
	int extent_index                     = 0;
	int result                           = 0;

	/* Initialize test
	 */
	result = libphdi_io_handle_initialize(
	          &io_handle,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libphdi_extent_table_initialize(
	          &extent_table,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test append_extent on fixed disk
	 */
	result = libphdi_extent_table_initialize_extents(
	          extent_table,
	          io_handle,
	          LIBPHDI_DISK_TYPE_FIXED,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libphdi_extent_table_append_extent(
	          NULL,
	          LIBPHDI_IMAGE_TYPE_PLAIN,
	          0,
	          8192,
	          0,
	          8192,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libphdi_extent_table_append_extent(
	          extent_table,
	          LIBPHDI_IMAGE_TYPE_COMPRESSED,
	          0,
	          8192,
	          0,
	          8192,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libphdi_extent_table_append_extent(
	          extent_table,
	          LIBPHDI_IMAGE_TYPE_UNKNOWN,
	          0,
	          8192,
	          0,
	          8192,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libphdi_extent_table_append_extent(
	          extent_table,
	          LIBPHDI_IMAGE_TYPE_PLAIN,
	          0,
	          8192,
	          -1,
	          8192,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libphdi_extent_table_append_extent(
	          extent_table,
	          LIBPHDI_IMAGE_TYPE_PLAIN,
	          0,
	          8192,
	          0,
	          16384,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libphdi_extent_table_append_extent(
	          extent_table,
	          LIBPHDI_IMAGE_TYPE_PLAIN,
	          0,
	          8192,
	          0,
	          8192,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test mixed image type error
	 */
	result = libphdi_extent_table_append_extent(
	          extent_table,
	          LIBPHDI_IMAGE_TYPE_COMPRESSED,
	          1,
	          8192,
	          0,
	          8192,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libphdi_extent_table_clear(
	          extent_table,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test append_extent & get_extent_file_at_offset on expanding disk
	 */
	result = libphdi_extent_table_initialize_extents(
	          extent_table,
	          io_handle,
	          LIBPHDI_DISK_TYPE_EXPANDING,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libphdi_extent_table_append_extent(
	          extent_table,
	          LIBPHDI_IMAGE_TYPE_PLAIN,
	          0,
	          80,
	          0,
	          8192,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libphdi_extent_table_append_extent(
	          extent_table,
	          LIBPHDI_IMAGE_TYPE_COMPRESSED,
	          0,
	          80,
	          512,
	          8192,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libphdi_extent_table_append_extent(
	          extent_table,
	          LIBPHDI_IMAGE_TYPE_COMPRESSED,
	          0,
	          80,
	          0,
	          8192,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Prepare file IO pool with synthetic sparse image
	 */
	result = libbfio_pool_initialize(
	          &file_io_pool,
	          0,
	          LIBBFIO_POOL_UNLIMITED_NUMBER_OF_OPEN_HANDLES,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = phdi_test_open_file_io_handle(
	          &file_io_handle,
	          phdi_test_extent_table_sparse_image_data,
	          80,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfio_pool_append_handle(
	          file_io_pool,
	          &entry_index,
	          file_io_handle,
	          LIBBFIO_OPEN_READ,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	file_io_handle = NULL;

	/* Test get_extent_file_at_offset regular case (triggers storage_image_read_element_data)
	 */
	result = libphdi_extent_table_get_extent_file_at_offset(
	          extent_table,
	          512,
	          file_io_pool,
	          &extent_index,
	          &extent_file_data_offset,
	          &extent_file,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "extent_index",
	 extent_index,
	 0 );

	PHDI_TEST_ASSERT_EQUAL_INT64(
	 "extent_file_data_offset",
	 extent_file_data_offset,
	 (int64_t) 512 );

	PHDI_TEST_ASSERT_IS_NOT_NULL(
	 "extent_file",
	 extent_file );

	PHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test get_extent_file_at_offset error cases
	 */
	result = libphdi_extent_table_get_extent_file_at_offset(
	          NULL,
	          0,
	          file_io_pool,
	          &extent_index,
	          &extent_file_data_offset,
	          &extent_file,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libphdi_extent_table_get_extent_file_at_offset(
	          extent_table,
	          -1,
	          file_io_pool,
	          &extent_index,
	          &extent_file_data_offset,
	          &extent_file,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	result = libphdi_extent_table_free(
	          &extent_table,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfio_pool_free(
	          &file_io_pool,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libphdi_io_handle_free(
	          &io_handle,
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
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	if( extent_table != NULL )
	{
		libphdi_extent_table_free(
		 &extent_table,
		 NULL );
	}
	if( file_io_pool != NULL )
	{
		libbfio_pool_free(
		 &file_io_pool,
		 NULL );
	}
	if( io_handle != NULL )
	{
		libphdi_io_handle_free(
		 &io_handle,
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
	 "libphdi_extent_table_initialize",
	 phdi_test_extent_table_initialize );

	PHDI_TEST_RUN(
	 "libphdi_extent_table_free",
	 phdi_test_extent_table_free );

	PHDI_TEST_RUN(
	 "libphdi_extent_table_clear",
	 phdi_test_extent_table_clear );

	PHDI_TEST_RUN(
	 "libphdi_extent_table_initialize_extents",
	 phdi_test_extent_table_initialize_extents );

	PHDI_TEST_RUN(
	 "libphdi_extent_table_append_and_get_extent",
	 phdi_test_extent_table_append_and_get_extent );

#endif /* defined( __GNUC__ ) && !defined( LIBPHDI_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBPHDI_DLL_IMPORT )
on_error:
	return( EXIT_FAILURE );
#endif
}
