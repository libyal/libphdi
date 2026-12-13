/*
 * Library sparse_image_header type test program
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
#include <byte_stream.h>
#include <file_stream.h>
#include <memory.h>
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "phdi_test_functions.h"
#include "phdi_test_libbfio.h"
#include "phdi_test_libcerror.h"
#include "phdi_test_libphdi.h"
#include "phdi_test_macros.h"
#include "phdi_test_memory.h"
#include "phdi_test_unused.h"

#include "../libphdi/libphdi_sparse_image_header.h"

uint8_t phdi_test_sparse_image_header_data1[ 64 ] = {
	0x57, 0x69, 0x74, 0x68, 0x6f, 0x75, 0x74, 0x46, 0x72, 0x65, 0x65, 0x53, 0x70, 0x61, 0x63, 0x65,
	0x02, 0x00, 0x00, 0x00, 0x10, 0x00, 0x00, 0x00, 0x68, 0x06, 0x00, 0x00, 0x00, 0x08, 0x00, 0x00,
	0x9a, 0x01, 0x00, 0x00, 0x00, 0xd0, 0x0c, 0x00, 0x00, 0x00, 0x00, 0x00, 0x70, 0x64, 0x32, 0x32,
	0x00, 0x08, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };

#if defined( __GNUC__ ) && !defined( LIBPHDI_DLL_IMPORT )

/* Tests the libphdi_sparse_image_header_initialize function
 * Returns 1 if successful or 0 if not
 */
int phdi_test_sparse_image_header_initialize(
     void )
{
	libcerror_error_t *error                           = NULL;
	libphdi_sparse_image_header_t *sparse_image_header = NULL;
	int result                                         = 0;

#if defined( HAVE_PHDI_TEST_MEMORY )
	int number_of_malloc_fail_tests                    = 1;
	int number_of_memset_fail_tests                    = 1;
	int test_number                                    = 0;
#endif

	/* Test regular cases
	 */
	result = libphdi_sparse_image_header_initialize(
	          &sparse_image_header,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_IS_NOT_NULL(
	 "sparse_image_header",
	 sparse_image_header );

	PHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libphdi_sparse_image_header_free(
	          &sparse_image_header,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_IS_NULL(
	 "sparse_image_header",
	 sparse_image_header );

	PHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libphdi_sparse_image_header_initialize(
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

	sparse_image_header = (libphdi_sparse_image_header_t *) 0x12345678UL;

	result = libphdi_sparse_image_header_initialize(
	          &sparse_image_header,
	          &error );

	sparse_image_header = NULL;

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
		/* Test libphdi_sparse_image_header_initialize with malloc failing
		 */
		phdi_test_malloc_attempts_before_fail = test_number;

		result = libphdi_sparse_image_header_initialize(
		          &sparse_image_header,
		          &error );

		if( phdi_test_malloc_attempts_before_fail != -1 )
		{
			phdi_test_malloc_attempts_before_fail = -1;

			if( sparse_image_header != NULL )
			{
				libphdi_sparse_image_header_free(
				 &sparse_image_header,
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
			 "sparse_image_header",
			 sparse_image_header );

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
		/* Test libphdi_sparse_image_header_initialize with memset failing
		 */
		phdi_test_memset_attempts_before_fail = test_number;

		result = libphdi_sparse_image_header_initialize(
		          &sparse_image_header,
		          &error );

		if( phdi_test_memset_attempts_before_fail != -1 )
		{
			phdi_test_memset_attempts_before_fail = -1;

			if( sparse_image_header != NULL )
			{
				libphdi_sparse_image_header_free(
				 &sparse_image_header,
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
			 "sparse_image_header",
			 sparse_image_header );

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
	if( sparse_image_header != NULL )
	{
		libphdi_sparse_image_header_free(
		 &sparse_image_header,
		 NULL );
	}
	return( 0 );
}

/* Tests the libphdi_sparse_image_header_free function
 * Returns 1 if successful or 0 if not
 */
int phdi_test_sparse_image_header_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libphdi_sparse_image_header_free(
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

/* Tests the libphdi_sparse_image_header_read_data function
 * Returns 1 if successful or 0 if not
 */
int phdi_test_sparse_image_header_read_data(
     void )
{
	uint8_t invalid_data[ 64 ];

	libcerror_error_t *error                           = NULL;
	libphdi_sparse_image_header_t *sparse_image_header = NULL;
	int result                                         = 0;

	/* Initialize test
	 */
	result = libphdi_sparse_image_header_initialize(
	          &sparse_image_header,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_IS_NOT_NULL(
	 "sparse_image_header",
	 sparse_image_header );

	PHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libphdi_sparse_image_header_read_data(
	          sparse_image_header,
	          phdi_test_sparse_image_header_data1,
	          64,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	PHDI_TEST_ASSERT_EQUAL_UINT32(
	 "sparse_image_header->block_size",
	 sparse_image_header->block_size,
	 2048 );

	PHDI_TEST_ASSERT_EQUAL_UINT32(
	 "sparse_image_header->number_of_allocation_table_entries",
	 sparse_image_header->number_of_allocation_table_entries,
	 410 );

	PHDI_TEST_ASSERT_EQUAL_UINT64(
	 "sparse_image_header->number_of_sectors",
	 sparse_image_header->number_of_sectors,
	 (uint64_t) 839680 );

	PHDI_TEST_ASSERT_EQUAL_UINT32(
	 "sparse_image_header->data_start_sector",
	 sparse_image_header->data_start_sector,
	 2048 );

	/* Test error cases
	 */
	result = libphdi_sparse_image_header_read_data(
	          NULL,
	          phdi_test_sparse_image_header_data1,
	          64,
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

	result = libphdi_sparse_image_header_read_data(
	          sparse_image_header,
	          NULL,
	          64,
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

	result = libphdi_sparse_image_header_read_data(
	          sparse_image_header,
	          phdi_test_sparse_image_header_data1,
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

	result = libphdi_sparse_image_header_read_data(
	          sparse_image_header,
	          phdi_test_sparse_image_header_data1,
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

	/* Test with invalid signature
	 */
	if( memory_copy(
	     invalid_data,
	     phdi_test_sparse_image_header_data1,
	     64 ) == NULL )
	{
		goto on_error;
	}

	invalid_data[ 0 ] = 'X';

	result = libphdi_sparse_image_header_read_data(
	          sparse_image_header,
	          invalid_data,
	          64,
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

	/* Test with unsupported format version
	 */
	if( memory_copy(
	     invalid_data,
	     phdi_test_sparse_image_header_data1,
	     64 ) == NULL )
	{
		goto on_error;
	}

	byte_stream_copy_from_uint32_little_endian(
	 &( invalid_data[ 16 ] ),
	 1 );

	result = libphdi_sparse_image_header_read_data(
	          sparse_image_header,
	          invalid_data,
	          64,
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

	/* Test with zero block size
	 */
	if( memory_copy(
	     invalid_data,
	     phdi_test_sparse_image_header_data1,
	     64 ) == NULL )
	{
		goto on_error;
	}

	byte_stream_copy_from_uint32_little_endian(
	 &( invalid_data[ 28 ] ),
	 0 );

	result = libphdi_sparse_image_header_read_data(
	          sparse_image_header,
	          invalid_data,
	          64,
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
	result = libphdi_sparse_image_header_free(
	          &sparse_image_header,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_IS_NULL(
	 "sparse_image_header",
	 sparse_image_header );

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
	if( sparse_image_header != NULL )
	{
		libphdi_sparse_image_header_free(
		 &sparse_image_header,
		 NULL );
	}
	return( 0 );
}

/* Tests the libphdi_sparse_image_header_read_file_io_handle function
 * Returns 1 if successful or 0 if not
 */
int phdi_test_sparse_image_header_read_file_io_handle(
     void )
{
	uint8_t invalid_data[ 64 ];

	libbfio_handle_t *file_io_handle                   = NULL;
	libcerror_error_t *error                           = NULL;
	libphdi_sparse_image_header_t *sparse_image_header = NULL;
	int result                                         = 0;

	/* Initialize test
	 */
	result = libphdi_sparse_image_header_initialize(
	          &sparse_image_header,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_IS_NOT_NULL(
	 "sparse_image_header",
	 sparse_image_header );

	PHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = phdi_test_open_file_io_handle(
	          &file_io_handle,
	          phdi_test_sparse_image_header_data1,
	          64,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_IS_NOT_NULL(
	 "file_io_handle",
	 file_io_handle );

	PHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libphdi_sparse_image_header_read_file_io_handle(
	          sparse_image_header,
	          file_io_handle,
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
	result = libphdi_sparse_image_header_read_file_io_handle(
	          NULL,
	          file_io_handle,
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

	result = libphdi_sparse_image_header_read_file_io_handle(
	          sparse_image_header,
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

	result = phdi_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	PHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test with truncated data
	 */
	result = phdi_test_open_file_io_handle(
	          &file_io_handle,
	          phdi_test_sparse_image_header_data1,
	          16,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_IS_NOT_NULL(
	 "file_io_handle",
	 file_io_handle );

	PHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libphdi_sparse_image_header_read_file_io_handle(
	          sparse_image_header,
	          file_io_handle,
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

	result = phdi_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	PHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test with invalid data
	 */
	if( memory_set(
	     invalid_data,
	     0,
	     64 ) == NULL )
	{
		goto on_error;
	}

	result = phdi_test_open_file_io_handle(
	          &file_io_handle,
	          invalid_data,
	          64,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_IS_NOT_NULL(
	 "file_io_handle",
	 file_io_handle );

	PHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libphdi_sparse_image_header_read_file_io_handle(
	          sparse_image_header,
	          file_io_handle,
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

	result = phdi_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	PHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Clean up
	 */
	result = libphdi_sparse_image_header_free(
	          &sparse_image_header,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_IS_NULL(
	 "sparse_image_header",
	 sparse_image_header );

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
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	if( sparse_image_header != NULL )
	{
		libphdi_sparse_image_header_free(
		 &sparse_image_header,
		 NULL );
	}
	return( 0 );
}

/* Tests the libphdi_sparse_image_header_get_block_size function
 * Returns 1 if successful or 0 if not
 */
int phdi_test_sparse_image_header_get_block_size(
     void )
{
	libcerror_error_t *error                           = NULL;
	libphdi_sparse_image_header_t *sparse_image_header = NULL;
	size64_t block_size                                = 0;
	int result                                         = 0;

	/* Initialize test
	 */
	result = libphdi_sparse_image_header_initialize(
	          &sparse_image_header,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_IS_NOT_NULL(
	 "sparse_image_header",
	 sparse_image_header );

	PHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libphdi_sparse_image_header_read_data(
	          sparse_image_header,
	          phdi_test_sparse_image_header_data1,
	          64,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libphdi_sparse_image_header_get_block_size(
	          sparse_image_header,
	          &block_size,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_EQUAL_UINT64(
	 "block_size",
	 block_size,
	 (uint64_t) ( 2048 * 512 ) );

	PHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libphdi_sparse_image_header_get_block_size(
	          NULL,
	          &block_size,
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

	result = libphdi_sparse_image_header_get_block_size(
	          sparse_image_header,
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
	result = libphdi_sparse_image_header_free(
	          &sparse_image_header,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_IS_NULL(
	 "sparse_image_header",
	 sparse_image_header );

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
	if( sparse_image_header != NULL )
	{
		libphdi_sparse_image_header_free(
		 &sparse_image_header,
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
	 "libphdi_sparse_image_header_initialize",
	 phdi_test_sparse_image_header_initialize );

	PHDI_TEST_RUN(
	 "libphdi_sparse_image_header_free",
	 phdi_test_sparse_image_header_free );

	PHDI_TEST_RUN(
	 "libphdi_sparse_image_header_read_data",
	 phdi_test_sparse_image_header_read_data );

	PHDI_TEST_RUN(
	 "libphdi_sparse_image_header_read_file_io_handle",
	 phdi_test_sparse_image_header_read_file_io_handle );

	PHDI_TEST_RUN(
	 "libphdi_sparse_image_header_get_block_size",
	 phdi_test_sparse_image_header_get_block_size );

#endif /* defined( __GNUC__ ) && !defined( LIBPHDI_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBPHDI_DLL_IMPORT )
on_error:
	return( EXIT_FAILURE );
#endif
}
