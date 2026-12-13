/*
 * Library storage_image type test program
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

#include "../libphdi/libphdi_block_descriptor.h"
#include "../libphdi/libphdi_storage_image.h"

#if defined( __GNUC__ ) && !defined( LIBPHDI_DLL_IMPORT )

/* Synthetic sparse image: 64-byte header + 16-byte BAT (4 entries)
 * block_size = 4 sectors (2048 bytes), 4 BAT entries, 16 sectors total
 * BAT: entry 0 -> sector 4, entry 1 -> 0 (sparse), entry 2 -> sector 8, entry 3 -> 0
 */
uint8_t phdi_test_storage_image_data1[ 80 ] = {
	'W', 'i', 't', 'h', 'o', 'u', 't', 'F', 'r', 'e', 'e', 'S', 'p', 'a', 'c', 'e',
	0x02, 0x00, 0x00, 0x00, 0x10, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x04, 0x00, 0x00, 0x00,
	0x04, 0x00, 0x00, 0x00, 0x10, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x70, 0x64, 0x32, 0x32,
	0x04, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x04, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x08, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };

/* Creates a file IO pool containing a single memory range handle
 * Returns 1 if successful or -1 on error
 */
int phdi_test_storage_image_open_file_io_pool(
     libbfio_pool_t **file_io_pool,
     uint8_t *data,
     size_t data_size,
     libcerror_error_t **error )
{
	libbfio_handle_t *file_io_handle = NULL;
	int entry_index                  = 0;

	if( libbfio_pool_initialize(
	     file_io_pool,
	     0,
	     LIBBFIO_POOL_UNLIMITED_NUMBER_OF_OPEN_HANDLES,
	     error ) != 1 )
	{
		goto on_error;
	}
	if( phdi_test_open_file_io_handle(
	     &file_io_handle,
	     data,
	     data_size,
	     error ) != 1 )
	{
		goto on_error;
	}
	if( libbfio_pool_append_handle(
	     *file_io_pool,
	     &entry_index,
	     file_io_handle,
	     LIBBFIO_OPEN_READ,
	     error ) != 1 )
	{
		goto on_error;
	}
	return( 1 );

on_error:
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	if( *file_io_pool != NULL )
	{
		libbfio_pool_free(
		 file_io_pool,
		 NULL );
	}
	return( -1 );
}

/* Tests the libphdi_storage_image_initialize function
 * Returns 1 if successful or 0 if not
 */
int phdi_test_storage_image_initialize(
     void )
{
	libcerror_error_t *error               = NULL;
	libphdi_storage_image_t *storage_image = NULL;
	int result                             = 0;

#if defined( HAVE_PHDI_TEST_MEMORY )
	int number_of_malloc_fail_tests        = 1;
	int number_of_memset_fail_tests        = 1;
	int test_number                        = 0;
#endif

	/* Test regular cases
	 */
	result = libphdi_storage_image_initialize(
	          &storage_image,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_IS_NOT_NULL(
	 "storage_image",
	 storage_image );

	PHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libphdi_storage_image_free(
	          &storage_image,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_IS_NULL(
	 "storage_image",
	 storage_image );

	PHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libphdi_storage_image_initialize(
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

	storage_image = (libphdi_storage_image_t *) 0x12345678UL;

	result = libphdi_storage_image_initialize(
	          &storage_image,
	          &error );

	storage_image = NULL;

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
		/* Test libphdi_storage_image_initialize with malloc failing
		 */
		phdi_test_malloc_attempts_before_fail = test_number;

		result = libphdi_storage_image_initialize(
		          &storage_image,
		          &error );

		if( phdi_test_malloc_attempts_before_fail != -1 )
		{
			phdi_test_malloc_attempts_before_fail = -1;

			if( storage_image != NULL )
			{
				libphdi_storage_image_free(
				 &storage_image,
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
			 "storage_image",
			 storage_image );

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
		/* Test libphdi_storage_image_initialize with memset failing
		 */
		phdi_test_memset_attempts_before_fail = test_number;

		result = libphdi_storage_image_initialize(
		          &storage_image,
		          &error );

		if( phdi_test_memset_attempts_before_fail != -1 )
		{
			phdi_test_memset_attempts_before_fail = -1;

			if( storage_image != NULL )
			{
				libphdi_storage_image_free(
				 &storage_image,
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
			 "storage_image",
			 storage_image );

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
	if( storage_image != NULL )
	{
		libphdi_storage_image_free(
		 &storage_image,
		 NULL );
	}
	return( 0 );
}

/* Tests the libphdi_storage_image_free function
 * Returns 1 if successful or 0 if not
 */
int phdi_test_storage_image_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libphdi_storage_image_free(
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

/* Tests the libphdi_storage_image_read_file_header,
 * libphdi_storage_image_read_block_allocation_table,
 * libphdi_storage_image_get_block_size and
 * libphdi_storage_image_get_block_descriptor_at_offset functions
 * Returns 1 if successful or 0 if not
 */
int phdi_test_storage_image_read_and_get(
     void )
{
	libbfio_pool_t *file_io_pool                 = NULL;
	libcerror_error_t *error                     = NULL;
	libphdi_block_descriptor_t *block_descriptor = NULL;
	libphdi_storage_image_t *storage_image       = NULL;
	size64_t block_size                          = 0;
	off64_t block_offset                         = 0;
	int result                                   = 0;

	/* Initialize test
	 */
	result = libphdi_storage_image_initialize(
	          &storage_image,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = phdi_test_storage_image_open_file_io_pool(
	          &file_io_pool,
	          phdi_test_storage_image_data1,
	          80,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test read_file_header error cases
	 */
	result = libphdi_storage_image_read_file_header(
	          NULL,
	          file_io_pool,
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

	result = libphdi_storage_image_read_file_header(
	          storage_image,
	          NULL,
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

	/* Test read_file_header regular case
	 */
	result = libphdi_storage_image_read_file_header(
	          storage_image,
	          file_io_pool,
	          0,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test read_file_header when already set
	 */
	result = libphdi_storage_image_read_file_header(
	          storage_image,
	          file_io_pool,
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

	/* Test get_block_size regular & error cases
	 */
	result = libphdi_storage_image_get_block_size(
	          storage_image,
	          &block_size,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_EQUAL_UINT64(
	 "block_size",
	 block_size,
	 (uint64_t) 2048 );

	PHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libphdi_storage_image_get_block_size(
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

	result = libphdi_storage_image_get_block_size(
	          storage_image,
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

	/* Test read_block_allocation_table error cases
	 */
	result = libphdi_storage_image_read_block_allocation_table(
	          NULL,
	          file_io_pool,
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

	result = libphdi_storage_image_read_block_allocation_table(
	          storage_image,
	          NULL,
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

	/* Test read_block_allocation_table regular case
	 */
	result = libphdi_storage_image_read_block_allocation_table(
	          storage_image,
	          file_io_pool,
	          0,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test read_block_allocation_table when already set
	 */
	result = libphdi_storage_image_read_block_allocation_table(
	          storage_image,
	          file_io_pool,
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

	/* Test get_block_descriptor_at_offset: allocated block 0
	 */
	result = libphdi_storage_image_get_block_descriptor_at_offset(
	          storage_image,
	          512,
	          &block_descriptor,
	          &block_offset,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_IS_NOT_NULL(
	 "block_descriptor",
	 block_descriptor );

	PHDI_TEST_ASSERT_EQUAL_INT64(
	 "block_descriptor->file_offset",
	 block_descriptor->file_offset,
	 (int64_t) ( 4 * 512 ) );

	PHDI_TEST_ASSERT_EQUAL_INT64(
	 "block_offset",
	 block_offset,
	 (int64_t) 512 );

	PHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test get_block_descriptor_at_offset: sparse block 1
	 */
	block_descriptor = NULL;

	result = libphdi_storage_image_get_block_descriptor_at_offset(
	          storage_image,
	          2048,
	          &block_descriptor,
	          &block_offset,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	PHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test get_block_descriptor_at_offset: allocated block 2
	 */
	result = libphdi_storage_image_get_block_descriptor_at_offset(
	          storage_image,
	          4096 + 100,
	          &block_descriptor,
	          &block_offset,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_IS_NOT_NULL(
	 "block_descriptor",
	 block_descriptor );

	PHDI_TEST_ASSERT_EQUAL_INT64(
	 "block_descriptor->file_offset",
	 block_descriptor->file_offset,
	 (int64_t) ( 8 * 512 ) );

	PHDI_TEST_ASSERT_EQUAL_INT64(
	 "block_offset",
	 block_offset,
	 (int64_t) 100 );

	PHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test get_block_descriptor_at_offset error cases
	 */
	result = libphdi_storage_image_get_block_descriptor_at_offset(
	          NULL,
	          0,
	          &block_descriptor,
	          &block_offset,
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

	result = libphdi_storage_image_get_block_descriptor_at_offset(
	          storage_image,
	          -1,
	          &block_descriptor,
	          &block_offset,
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
	result = libphdi_storage_image_free(
	          &storage_image,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_IS_NULL(
	 "storage_image",
	 storage_image );

	PHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libbfio_pool_free(
	          &file_io_pool,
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
	if( storage_image != NULL )
	{
		libphdi_storage_image_free(
		 &storage_image,
		 NULL );
	}
	if( file_io_pool != NULL )
	{
		libbfio_pool_free(
		 &file_io_pool,
		 NULL );
	}
	return( 0 );
}

/* Tests the libphdi_storage_image_read_segment_data and
 * libphdi_storage_image_seek_segment_offset functions
 * Returns 1 if successful or 0 if not
 */
int phdi_test_storage_image_segment_io(
     void )
{
	uint8_t buffer[ 16 ];

	libbfio_pool_t *file_io_pool = NULL;
	libcerror_error_t *error     = NULL;
	ssize_t read_count           = 0;
	off64_t offset               = 0;
	int result                   = 0;

	/* Initialize test
	 */
	result = phdi_test_storage_image_open_file_io_pool(
	          &file_io_pool,
	          phdi_test_storage_image_data1,
	          80,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test seek_segment_offset regular & error cases
	 */
	offset = libphdi_storage_image_seek_segment_offset(
	          NULL,
	          file_io_pool,
	          0,
	          0,
	          16,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) 16 );

	PHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	offset = libphdi_storage_image_seek_segment_offset(
	          NULL,
	          NULL,
	          0,
	          0,
	          16,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) -1 );

	PHDI_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test read_segment_data regular & error cases
	 */
	read_count = libphdi_storage_image_read_segment_data(
	              NULL,
	              file_io_pool,
	              0,
	              0,
	              buffer,
	              16,
	              0,
	              0,
	              &error );

	PHDI_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 16 );

	PHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	read_count = libphdi_storage_image_read_segment_data(
	              NULL,
	              NULL,
	              0,
	              0,
	              buffer,
	              16,
	              0,
	              0,
	              &error );

	PHDI_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	PHDI_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	result = libbfio_pool_free(
	          &file_io_pool,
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
	if( file_io_pool != NULL )
	{
		libbfio_pool_free(
		 &file_io_pool,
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
	 "libphdi_storage_image_initialize",
	 phdi_test_storage_image_initialize );

	PHDI_TEST_RUN(
	 "libphdi_storage_image_free",
	 phdi_test_storage_image_free );

	PHDI_TEST_RUN(
	 "libphdi_storage_image_read_and_get",
	 phdi_test_storage_image_read_and_get );

	PHDI_TEST_RUN(
	 "libphdi_storage_image_segment_io",
	 phdi_test_storage_image_segment_io );

#endif /* defined( __GNUC__ ) && !defined( LIBPHDI_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBPHDI_DLL_IMPORT )
on_error:
	return( EXIT_FAILURE );
#endif
}
