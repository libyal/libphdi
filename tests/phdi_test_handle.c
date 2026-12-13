/*
 * Library handle type test program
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
#include <narrow_string.h>
#include <system_string.h>
#include <types.h>
#include <wide_string.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#if defined( HAVE_SYS_TIME_H )
#include <sys/time.h>
#endif

#include <time.h>

#include "phdi_test_functions.h"
#include "phdi_test_getopt.h"
#include "phdi_test_libbfio.h"
#include "phdi_test_libcerror.h"
#include "phdi_test_libcpath.h"
#include "phdi_test_libphdi.h"
#include "phdi_test_macros.h"
#include "phdi_test_memory.h"

#include "../libphdi/libphdi_handle.h"

#if defined( HAVE_WIDE_SYSTEM_CHARACTER ) && SIZEOF_WCHAR_T != 2 && SIZEOF_WCHAR_T != 4
#error Unsupported size of wchar_t
#endif

/* Define to make phdi_test_handle generate verbose output
#define PHDI_TEST_HANDLE_VERBOSE
 */

#define PHDI_TEST_HANDLE_READ_BUFFER_SIZE	4096

#if !defined( LIBPHDI_HAVE_BFIO )

LIBPHDI_EXTERN \
int libphdi_check_file_signature_file_io_handle(
     libbfio_handle_t *file_io_handle,
     libcerror_error_t **error );

LIBPHDI_EXTERN \
int libphdi_handle_open_file_io_handle(
     libphdi_handle_t *handle,
     libbfio_handle_t *file_io_handle,
     int access_flags,
     libphdi_error_t **error );

#endif /* !defined( LIBPHDI_HAVE_BFIO ) */

/* Creates and opens a source handle
 * Returns 1 if successful or -1 on error
 */
int phdi_test_handle_open_source(
     libphdi_handle_t **handle,
     const system_character_t *source,
     libbfio_handle_t *file_io_handle,
     libcerror_error_t **error )
{
	static char *function = "phdi_test_handle_open_source";
	size_t string_length  = 0;
	int result            = 0;

	if( handle == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid handle.",
		 function );

		return( -1 );
	}
	if( file_io_handle == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid file IO handle.",
		 function );

		return( -1 );
	}
	if( libphdi_handle_initialize(
	     handle,
	     error ) != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_INITIALIZE_FAILED,
		 "%s: unable to initialize handle.",
		 function );

		goto on_error;
	}
	result = libphdi_handle_open_file_io_handle(
	          *handle,
	          file_io_handle,
	          LIBPHDI_OPEN_READ,
	          error );

	if( result != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_IO,
		 LIBCERROR_IO_ERROR_OPEN_FAILED,
		 "%s: unable to open handle.",
		 function );

		goto on_error;
	}
	string_length = system_string_length(
	                 source );

	while( string_length > 0 )
	{
		if( source[ string_length - 1 ] == LIBCPATH_SEPARATOR )
		{
			break;
		}
		string_length--;
	}
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	result = libphdi_handle_set_extent_data_files_path_wide(
	          *handle,
	          source,
	          string_length,
	          error );
#else
	result = libphdi_handle_set_extent_data_files_path(
	          *handle,
	          source,
	          string_length,
	          error );
#endif
	if( result != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_SET_FAILED,
		 "%s: unable to set extent data files path.",
		 function );

		goto on_error;
	}
	if( libphdi_handle_open_extent_data_files(
	     *handle,
	     error ) != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_IO,
		 LIBCERROR_IO_ERROR_OPEN_FAILED,
		 "%s: unable to open extent data files.",
		 function );

		goto on_error;
	}
	return( 1 );

on_error:
	if( *handle != NULL )
	{
		libphdi_handle_free(
		 handle,
		 NULL );
	}
	return( -1 );
}

/* Closes and frees a source handle
 * Returns 1 if successful or -1 on error
 */
int phdi_test_handle_close_source(
     libphdi_handle_t **handle,
     libcerror_error_t **error )
{
	static char *function = "phdi_test_handle_close_source";
	int result            = 0;

	if( handle == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid handle.",
		 function );

		return( -1 );
	}
	if( libphdi_handle_close(
	     *handle,
	     error ) != 0 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_IO,
		 LIBCERROR_IO_ERROR_CLOSE_FAILED,
		 "%s: unable to close handle.",
		 function );

		result = -1;
	}
	if( libphdi_handle_free(
	     handle,
	     error ) != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_FINALIZE_FAILED,
		 "%s: unable to free handle.",
		 function );

		result = -1;
	}
	return( result );
}

/* Tests the libphdi_handle_initialize function
 * Returns 1 if successful or 0 if not
 */
int phdi_test_handle_initialize(
     void )
{
	libcerror_error_t *error        = NULL;
	libphdi_handle_t *handle        = NULL;
	int result                      = 0;

#if defined( HAVE_PHDI_TEST_MEMORY )
	int number_of_malloc_fail_tests = 1;
	int number_of_memset_fail_tests = 1;
	int test_number                 = 0;
#endif

	/* Test regular cases
	 */
	result = libphdi_handle_initialize(
	          &handle,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_IS_NOT_NULL(
	 "handle",
	 handle );

	PHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libphdi_handle_free(
	          &handle,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_IS_NULL(
	 "handle",
	 handle );

	PHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libphdi_handle_initialize(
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

	handle = (libphdi_handle_t *) 0x12345678UL;

	result = libphdi_handle_initialize(
	          &handle,
	          &error );

	handle = NULL;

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
		/* Test libphdi_handle_initialize with malloc failing
		 */
		phdi_test_malloc_attempts_before_fail = test_number;

		result = libphdi_handle_initialize(
		          &handle,
		          &error );

		if( phdi_test_malloc_attempts_before_fail != -1 )
		{
			phdi_test_malloc_attempts_before_fail = -1;

			if( handle != NULL )
			{
				libphdi_handle_free(
				 &handle,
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
			 "handle",
			 handle );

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
		/* Test libphdi_handle_initialize with memset failing
		 */
		phdi_test_memset_attempts_before_fail = test_number;

		result = libphdi_handle_initialize(
		          &handle,
		          &error );

		if( phdi_test_memset_attempts_before_fail != -1 )
		{
			phdi_test_memset_attempts_before_fail = -1;

			if( handle != NULL )
			{
				libphdi_handle_free(
				 &handle,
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
			 "handle",
			 handle );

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
	if( handle != NULL )
	{
		libphdi_handle_free(
		 &handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libphdi_handle_free function
 * Returns 1 if successful or 0 if not
 */
int phdi_test_handle_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libphdi_handle_free(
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

/* Tests the libphdi_handle_open function
 * Returns 1 if successful or 0 if not
 */
int phdi_test_handle_open(
     const system_character_t *source )
{
	char narrow_source[ 256 ];

	libcerror_error_t *error = NULL;
	libphdi_handle_t *handle = NULL;
	int result               = 0;

	/* Initialize test
	 */
	result = phdi_test_get_narrow_source(
	          source,
	          narrow_source,
	          256,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libphdi_handle_initialize(
	          &handle,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_IS_NOT_NULL(
	 "handle",
	 handle );

	PHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test open
	 */
	result = libphdi_handle_open(
	          handle,
	          narrow_source,
	          LIBPHDI_OPEN_READ,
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
	result = libphdi_handle_open(
	          NULL,
	          narrow_source,
	          LIBPHDI_OPEN_READ,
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

	result = libphdi_handle_open(
	          handle,
	          NULL,
	          LIBPHDI_OPEN_READ,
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

	result = libphdi_handle_open(
	          handle,
	          narrow_source,
	          -1,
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

	/* Test open when already opened
	 */
	result = libphdi_handle_open(
	          handle,
	          narrow_source,
	          LIBPHDI_OPEN_READ,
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
	result = libphdi_handle_free(
	          &handle,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_IS_NULL(
	 "handle",
	 handle );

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
	if( handle != NULL )
	{
		libphdi_handle_free(
		 &handle,
		 NULL );
	}
	return( 0 );
}

#if defined( HAVE_WIDE_CHARACTER_TYPE )

/* Tests the libphdi_handle_open_wide function
 * Returns 1 if successful or 0 if not
 */
int phdi_test_handle_open_wide(
     const system_character_t *source )
{
	wchar_t wide_source[ 256 ];

	libcerror_error_t *error = NULL;
	libphdi_handle_t *handle = NULL;
	int result               = 0;

	/* Initialize test
	 */
	result = phdi_test_get_wide_source(
	          source,
	          wide_source,
	          256,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libphdi_handle_initialize(
	          &handle,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_IS_NOT_NULL(
	 "handle",
	 handle );

	PHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test open
	 */
	result = libphdi_handle_open_wide(
	          handle,
	          wide_source,
	          LIBPHDI_OPEN_READ,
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
	result = libphdi_handle_open_wide(
	          NULL,
	          wide_source,
	          LIBPHDI_OPEN_READ,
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

	result = libphdi_handle_open_wide(
	          handle,
	          NULL,
	          LIBPHDI_OPEN_READ,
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

	result = libphdi_handle_open_wide(
	          handle,
	          wide_source,
	          -1,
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

	/* Test open when already opened
	 */
	result = libphdi_handle_open_wide(
	          handle,
	          wide_source,
	          LIBPHDI_OPEN_READ,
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
	result = libphdi_handle_free(
	          &handle,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_IS_NULL(
	 "handle",
	 handle );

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
	if( handle != NULL )
	{
		libphdi_handle_free(
		 &handle,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

/* Tests the libphdi_handle_open_file_io_handle function
 * Returns 1 if successful or 0 if not
 */
int phdi_test_handle_open_file_io_handle(
     const system_character_t *source )
{
	libbfio_handle_t *file_io_handle = NULL;
	libcerror_error_t *error         = NULL;
	libphdi_handle_t *handle         = NULL;
	size_t string_length             = 0;
	int result                       = 0;

	/* Initialize test
	 */
	result = libbfio_file_initialize(
	          &file_io_handle,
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

	string_length = system_string_length(
	                 source );

#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	result = libbfio_file_set_name_wide(
	          file_io_handle,
	          source,
	          string_length,
	          &error );
#else
	result = libbfio_file_set_name(
	          file_io_handle,
	          source,
	          string_length,
	          &error );
#endif
	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libphdi_handle_initialize(
	          &handle,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_IS_NOT_NULL(
	 "handle",
	 handle );

	PHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test open
	 */
	result = libphdi_handle_open_file_io_handle(
	          handle,
	          file_io_handle,
	          LIBPHDI_OPEN_READ,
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
	result = libphdi_handle_open_file_io_handle(
	          NULL,
	          file_io_handle,
	          LIBPHDI_OPEN_READ,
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

	result = libphdi_handle_open_file_io_handle(
	          handle,
	          NULL,
	          LIBPHDI_OPEN_READ,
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

	result = libphdi_handle_open_file_io_handle(
	          handle,
	          file_io_handle,
	          -1,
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

	/* Test open when already opened
	 */
	result = libphdi_handle_open_file_io_handle(
	          handle,
	          file_io_handle,
	          LIBPHDI_OPEN_READ,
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
	result = libphdi_handle_free(
	          &handle,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_IS_NULL(
	 "handle",
	 handle );

	PHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libbfio_handle_free(
	          &file_io_handle,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_IS_NULL(
	 "file_io_handle",
	 file_io_handle );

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
	if( handle != NULL )
	{
		libphdi_handle_free(
		 &handle,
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

/* Tests the libphdi_handle_close function
 * Returns 1 if successful or 0 if not
 */
int phdi_test_handle_close(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libphdi_handle_close(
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

/* Tests the libphdi_handle_open and libphdi_handle_close functions
 * Returns 1 if successful or 0 if not
 */
int phdi_test_handle_open_close(
     const system_character_t *source )
{
	libcerror_error_t *error = NULL;
	libphdi_handle_t *handle = NULL;
	int result               = 0;

	/* Initialize test
	 */
	result = libphdi_handle_initialize(
	          &handle,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_IS_NOT_NULL(
	 "handle",
	 handle );

	PHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test open and close
	 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	result = libphdi_handle_open_wide(
	          handle,
	          source,
	          LIBPHDI_OPEN_READ,
	          &error );
#else
	result = libphdi_handle_open(
	          handle,
	          source,
	          LIBPHDI_OPEN_READ,
	          &error );
#endif

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libphdi_handle_close(
	          handle,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	PHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test open and close a second time to validate clean up on close
	 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	result = libphdi_handle_open_wide(
	          handle,
	          source,
	          LIBPHDI_OPEN_READ,
	          &error );
#else
	result = libphdi_handle_open(
	          handle,
	          source,
	          LIBPHDI_OPEN_READ,
	          &error );
#endif

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libphdi_handle_close(
	          handle,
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
	result = libphdi_handle_free(
	          &handle,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_IS_NULL(
	 "handle",
	 handle );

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
	if( handle != NULL )
	{
		libphdi_handle_free(
		 &handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libphdi_handle_signal_abort function
 * Returns 1 if successful or 0 if not
 */
int phdi_test_handle_signal_abort(
     libphdi_handle_t *handle )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = libphdi_handle_signal_abort(
	          handle,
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
	result = libphdi_handle_signal_abort(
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

/* Tests the libphdi_handle_read_buffer function
 * Returns 1 if successful or 0 if not
 */
int phdi_test_handle_read_buffer(
     libphdi_handle_t *handle )
{
	uint8_t buffer[ PHDI_TEST_HANDLE_READ_BUFFER_SIZE ];

	libcerror_error_t *error      = NULL;
	time_t timestamp              = 0;
	size64_t media_size           = 0;
	size64_t remaining_media_size = 0;
	size_t read_size              = 0;
	ssize_t read_count            = 0;
	off64_t offset                = 0;
	off64_t read_offset           = 0;
	int number_of_tests           = 1024;
	int random_number             = 0;
	int result                    = 0;
	int test_number               = 0;

	/* Determine size
	 */
	result = libphdi_handle_get_media_size(
	          handle,
	          &media_size,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Reset offset to 0
	 */
	offset = libphdi_handle_seek_offset(
	          handle,
	          0,
	          SEEK_SET,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) 0 );

	PHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	read_size = PHDI_TEST_HANDLE_READ_BUFFER_SIZE;

	if( media_size < PHDI_TEST_HANDLE_READ_BUFFER_SIZE )
	{
		read_size = (size_t) media_size;
	}
	read_count = libphdi_handle_read_buffer(
	              handle,
	              buffer,
	              PHDI_TEST_HANDLE_READ_BUFFER_SIZE,
	              &error );

	PHDI_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) read_size );

	PHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	if( media_size > 8 )
	{
		/* Set offset to media_size - 8
		 */
		offset = libphdi_handle_seek_offset(
		          handle,
		          -8,
		          SEEK_END,
		          &error );

		PHDI_TEST_ASSERT_EQUAL_INT64(
		 "offset",
		 offset,
		 (int64_t) media_size - 8 );

		PHDI_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		/* Read buffer on media_size boundary
		 */
		read_count = libphdi_handle_read_buffer(
		              handle,
		              buffer,
		              PHDI_TEST_HANDLE_READ_BUFFER_SIZE,
		              &error );

		PHDI_TEST_ASSERT_EQUAL_SSIZE(
		 "read_count",
		 read_count,
		 (ssize_t) 8 );

		PHDI_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		/* Read buffer beyond media_size boundary
		 */
		read_count = libphdi_handle_read_buffer(
		              handle,
		              buffer,
		              PHDI_TEST_HANDLE_READ_BUFFER_SIZE,
		              &error );

		PHDI_TEST_ASSERT_EQUAL_SSIZE(
		 "read_count",
		 read_count,
		 (ssize_t) 0 );

		PHDI_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	/* Stress test read buffer
	 */
	timestamp = time(
	             NULL );

	srand(
	 (unsigned int) timestamp );

	offset = libphdi_handle_seek_offset(
	          handle,
	          0,
	          SEEK_SET,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) 0 );

	PHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	remaining_media_size = media_size;

	for( test_number = 0;
	     test_number < number_of_tests;
	     test_number++ )
	{
		random_number = rand();

		PHDI_TEST_ASSERT_GREATER_THAN_INT(
		 "random_number",
		 random_number,
		 -1 );

		read_size = (size_t) random_number % PHDI_TEST_HANDLE_READ_BUFFER_SIZE;

#if defined( PHDI_TEST_HANDLE_VERBOSE )
		fprintf(
		 stdout,
		 "libphdi_handle_read_buffer: at offset: %" PRIi64 " (0x%08" PRIx64 ") of size: %" PRIzd "\n",
		 read_offset,
		 read_offset,
		 read_size );
#endif
		read_count = libphdi_handle_read_buffer(
		              handle,
		              buffer,
		              read_size,
		              &error );

		if( read_size > remaining_media_size )
		{
			read_size = (size_t) remaining_media_size;
		}
		PHDI_TEST_ASSERT_EQUAL_SSIZE(
		 "read_count",
		 read_count,
		 (ssize_t) read_size );

		PHDI_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		read_offset += read_count;

		result = libphdi_handle_get_offset(
		          handle,
		          &offset,
		          &error );

		PHDI_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		PHDI_TEST_ASSERT_EQUAL_INT64(
		 "offset",
		 offset,
		 read_offset );

		PHDI_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		remaining_media_size -= read_count;

		if( remaining_media_size == 0 )
		{
			offset = libphdi_handle_seek_offset(
			          handle,
			          0,
			          SEEK_SET,
			          &error );

			PHDI_TEST_ASSERT_EQUAL_INT64(
			 "offset",
			 offset,
			 (int64_t) 0 );

			PHDI_TEST_ASSERT_IS_NULL(
			 "error",
			 error );

			read_offset = 0;

			remaining_media_size = media_size;
		}
	}
	/* Reset offset to 0
	 */
	offset = libphdi_handle_seek_offset(
	          handle,
	          0,
	          SEEK_SET,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) 0 );

	PHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	read_count = libphdi_handle_read_buffer(
	              NULL,
	              buffer,
	              PHDI_TEST_HANDLE_READ_BUFFER_SIZE,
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

	read_count = libphdi_handle_read_buffer(
	              handle,
	              NULL,
	              PHDI_TEST_HANDLE_READ_BUFFER_SIZE,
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

	read_count = libphdi_handle_read_buffer(
	              handle,
	              buffer,
	              (size_t) SSIZE_MAX + 1,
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

#if defined( HAVE_PHDI_TEST_RWLOCK )

	/* Test libphdi_handle_read_buffer with pthread_rwlock_wrlock failing in libcthreads_read_write_lock_grab_for_write
	 */
	phdi_test_pthread_rwlock_wrlock_attempts_before_fail = 0;

	read_count = libphdi_handle_read_buffer(
	              handle,
	              buffer,
	              PHDI_TEST_PARTITION_READ_BUFFER_SIZE,
	              &error );

	if( phdi_test_pthread_rwlock_wrlock_attempts_before_fail != -1 )
	{
		phdi_test_pthread_rwlock_wrlock_attempts_before_fail = -1;
	}
	else
	{
		PHDI_TEST_ASSERT_EQUAL_SSIZE(
		 "read_count",
		 read_count,
		 (ssize_t) -1 );

		PHDI_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
	/* Test libphdi_handle_read_buffer with pthread_rwlock_unlock failing in libcthreads_read_write_lock_release_for_write
	 */
	phdi_test_pthread_rwlock_unlock_attempts_before_fail = 0;

	read_count = libphdi_handle_read_buffer(
	              handle,
	              buffer,
	              PHDI_TEST_PARTITION_READ_BUFFER_SIZE,
	              &error );

	if( phdi_test_pthread_rwlock_unlock_attempts_before_fail != -1 )
	{
		phdi_test_pthread_rwlock_unlock_attempts_before_fail = -1;
	}
	else
	{
		PHDI_TEST_ASSERT_EQUAL_SSIZE(
		 "read_count",
		 read_count,
		 (ssize_t) -1 );

		PHDI_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
#endif /* defined( HAVE_PHDI_TEST_RWLOCK ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libphdi_handle_read_buffer_at_offset function
 * Returns 1 if successful or 0 if not
 */
int phdi_test_handle_read_buffer_at_offset(
     libphdi_handle_t *handle )
{
	uint8_t buffer[ PHDI_TEST_HANDLE_READ_BUFFER_SIZE ];

	libcerror_error_t *error      = NULL;
	time_t timestamp              = 0;
	size64_t media_size           = 0;
	size64_t remaining_media_size = 0;
	size_t read_size              = 0;
	ssize_t read_count            = 0;
	off64_t offset                = 0;
	off64_t read_offset           = 0;
	int number_of_tests           = 1024;
	int random_number             = 0;
	int result                    = 0;
	int test_number               = 0;

	/* Determine size
	 */
	result = libphdi_handle_get_media_size(
	          handle,
	          &media_size,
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
	read_size = PHDI_TEST_HANDLE_READ_BUFFER_SIZE;

	if( media_size < PHDI_TEST_HANDLE_READ_BUFFER_SIZE )
	{
		read_size = (size_t) media_size;
	}
	read_count = libphdi_handle_read_buffer_at_offset(
	              handle,
	              buffer,
	              PHDI_TEST_HANDLE_READ_BUFFER_SIZE,
	              0,
	              &error );

	PHDI_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) read_size );

	PHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	if( media_size > 8 )
	{
		/* Read buffer on media_size boundary
		 */
		read_count = libphdi_handle_read_buffer_at_offset(
		              handle,
		              buffer,
		              PHDI_TEST_HANDLE_READ_BUFFER_SIZE,
		              media_size - 8,
		              &error );

		PHDI_TEST_ASSERT_EQUAL_SSIZE(
		 "read_count",
		 read_count,
		 (ssize_t) 8 );

		PHDI_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		/* Read buffer beyond media_size boundary
		 */
		read_count = libphdi_handle_read_buffer_at_offset(
		              handle,
		              buffer,
		              PHDI_TEST_HANDLE_READ_BUFFER_SIZE,
		              media_size + 8,
		              &error );

		PHDI_TEST_ASSERT_EQUAL_SSIZE(
		 "read_count",
		 read_count,
		 (ssize_t) 0 );

		PHDI_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	/* Stress test read buffer
	 */
	timestamp = time(
	             NULL );

	srand(
	 (unsigned int) timestamp );

	for( test_number = 0;
	     test_number < number_of_tests;
	     test_number++ )
	{
		random_number = rand();

		PHDI_TEST_ASSERT_GREATER_THAN_INT(
		 "random_number",
		 random_number,
		 -1 );

		if( media_size > 0 )
		{
			read_offset = (off64_t) random_number % media_size;
		}
		read_size = (size_t) random_number % PHDI_TEST_HANDLE_READ_BUFFER_SIZE;

#if defined( PHDI_TEST_HANDLE_VERBOSE )
		fprintf(
		 stdout,
		 "libphdi_handle_read_buffer_at_offset: at offset: %" PRIi64 " (0x%08" PRIx64 ") of size: %" PRIzd "\n",
		 read_offset,
		 read_offset,
		 read_size );
#endif
		read_count = libphdi_handle_read_buffer_at_offset(
		              handle,
		              buffer,
		              read_size,
		              read_offset,
		              &error );

		remaining_media_size = media_size - read_offset;

		if( read_size > remaining_media_size )
		{
			read_size = (size_t) remaining_media_size;
		}
		PHDI_TEST_ASSERT_EQUAL_SSIZE(
		 "read_count",
		 read_count,
		 (ssize_t) read_size );

		PHDI_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		read_offset += read_count;

		result = libphdi_handle_get_offset(
		          handle,
		          &offset,
		          &error );

		PHDI_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		PHDI_TEST_ASSERT_EQUAL_INT64(
		 "offset",
		 offset,
		 read_offset );

		PHDI_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	/* Test error cases
	 */
	read_count = libphdi_handle_read_buffer_at_offset(
	              NULL,
	              buffer,
	              PHDI_TEST_HANDLE_READ_BUFFER_SIZE,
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

	read_count = libphdi_handle_read_buffer_at_offset(
	              handle,
	              NULL,
	              PHDI_TEST_HANDLE_READ_BUFFER_SIZE,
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

	read_count = libphdi_handle_read_buffer_at_offset(
	              handle,
	              buffer,
	              (size_t) SSIZE_MAX + 1,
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

	read_count = libphdi_handle_read_buffer_at_offset(
	              handle,
	              buffer,
	              PHDI_TEST_HANDLE_READ_BUFFER_SIZE,
	              -1,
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

#if defined( HAVE_PHDI_TEST_RWLOCK )

	/* Test libphdi_handle_read_buffer_at_offset with pthread_rwlock_wrlock failing in libcthreads_read_write_lock_grab_for_write
	 */
	phdi_test_pthread_rwlock_wrlock_attempts_before_fail = 0;

	read_count = libphdi_handle_read_buffer_at_offset(
	              handle,
	              buffer,
	              PHDI_TEST_HANDLE_READ_BUFFER_SIZE,
	              0,
	              &error );

	if( phdi_test_pthread_rwlock_wrlock_attempts_before_fail != -1 )
	{
		phdi_test_pthread_rwlock_wrlock_attempts_before_fail = -1;
	}
	else
	{
		PHDI_TEST_ASSERT_EQUAL_SSIZE(
		 "read_count",
		 read_count,
		 (ssize_t) -1 );

		PHDI_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
	/* Test libphdi_handle_read_buffer_at_offset with pthread_rwlock_unlock failing in libcthreads_read_write_lock_release_for_write
	 */
	phdi_test_pthread_rwlock_unlock_attempts_before_fail = 0;

	read_count = libphdi_handle_read_buffer_at_offset(
	              handle,
	              buffer,
	              PHDI_TEST_HANDLE_READ_BUFFER_SIZE,
	              0,
	              &error );

	if( phdi_test_pthread_rwlock_unlock_attempts_before_fail != -1 )
	{
		phdi_test_pthread_rwlock_unlock_attempts_before_fail = -1;
	}
	else
	{
		PHDI_TEST_ASSERT_EQUAL_SSIZE(
		 "read_count",
		 read_count,
		 (ssize_t) -1 );

		PHDI_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
#endif /* defined( HAVE_PHDI_TEST_RWLOCK ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libphdi_handle_seek_offset function
 * Returns 1 if successful or 0 if not
 */
int phdi_test_handle_seek_offset(
     libphdi_handle_t *handle )
{
	libcerror_error_t *error = NULL;
	size64_t size            = 0;
	off64_t offset           = 0;

	/* Test regular cases
	 */
	offset = libphdi_handle_seek_offset(
	          handle,
	          0,
	          SEEK_END,
	          &error );

	PHDI_TEST_ASSERT_NOT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) -1 );

	PHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	size = (size64_t) offset;

	offset = libphdi_handle_seek_offset(
	          handle,
	          1024,
	          SEEK_SET,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) 1024 );

	PHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	offset = libphdi_handle_seek_offset(
	          handle,
	          -512,
	          SEEK_CUR,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) 512 );

	PHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	offset = libphdi_handle_seek_offset(
	          handle,
	          (off64_t) ( size + 512 ),
	          SEEK_SET,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) ( size + 512 ) );

	PHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Reset offset to 0
	 */
	offset = libphdi_handle_seek_offset(
	          handle,
	          0,
	          SEEK_SET,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) 0 );

	PHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	offset = libphdi_handle_seek_offset(
	          NULL,
	          0,
	          SEEK_SET,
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

	offset = libphdi_handle_seek_offset(
	          handle,
	          -1,
	          SEEK_SET,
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

	offset = libphdi_handle_seek_offset(
	          handle,
	          -1,
	          SEEK_CUR,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) -1 );

	PHDI_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	offset = libphdi_handle_seek_offset(
	          handle,
	          (off64_t) ( -1 * ( size + 1 ) ),
	          SEEK_END,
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

#if defined( HAVE_PHDI_TEST_RWLOCK )

	/* Test libphdi_handle_seek_offset with pthread_rwlock_wrlock failing in libcthreads_read_write_lock_grab_for_write
	 */
	phdi_test_pthread_rwlock_wrlock_attempts_before_fail = 0;

	offset = libphdi_handle_seek_offset(
	          handle,
	          0,
	          SEEK_SET,
	          &error );

	if( phdi_test_pthread_rwlock_wrlock_attempts_before_fail != -1 )
	{
		phdi_test_pthread_rwlock_wrlock_attempts_before_fail = -1;
	}
	else
	{
		PHDI_TEST_ASSERT_EQUAL_INT64(
		 "offset",
		 (int64_t) offset,
		 (int64_t) -1 );

		PHDI_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
	/* Test libphdi_handle_seek_offset with pthread_rwlock_unlock failing in libcthreads_read_write_lock_release_for_write
	 */
	phdi_test_pthread_rwlock_unlock_attempts_before_fail = 0;

	offset = libphdi_handle_seek_offset(
	          handle,
	          0,
	          SEEK_SET,
	          &error );

	if( phdi_test_pthread_rwlock_unlock_attempts_before_fail != -1 )
	{
		phdi_test_pthread_rwlock_unlock_attempts_before_fail = -1;
	}
	else
	{
		PHDI_TEST_ASSERT_EQUAL_INT64(
		 "offset",
		 (int64_t) offset,
		 (int64_t) -1 );

		PHDI_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
#endif /* defined( HAVE_PHDI_TEST_RWLOCK ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libphdi_handle_get_offset function
 * Returns 1 if successful or 0 if not
 */
int phdi_test_handle_get_offset(
     libphdi_handle_t *handle )
{
	libcerror_error_t *error = NULL;
	off64_t offset           = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = libphdi_handle_get_offset(
	          handle,
	          &offset,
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
	result = libphdi_handle_get_offset(
	          NULL,
	          &offset,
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

	result = libphdi_handle_get_offset(
	          handle,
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

/* Tests the libphdi_handle_get_media_size function
 * Returns 1 if successful or 0 if not
 */
int phdi_test_handle_get_media_size(
     libphdi_handle_t *handle )
{
	libcerror_error_t *error = NULL;
	size64_t media_size      = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = libphdi_handle_get_media_size(
	          handle,
	          &media_size,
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
	result = libphdi_handle_get_media_size(
	          NULL,
	          &media_size,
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

	result = libphdi_handle_get_media_size(
	          handle,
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

/* Tests the libphdi_handle_get_number_of_extents function
 * Returns 1 if successful or 0 if not
 */
int phdi_test_handle_get_number_of_extents(
      libphdi_handle_t *handle )
{
	libcerror_error_t *error = NULL;
	int number_of_extents    = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = libphdi_handle_get_number_of_extents(
	          handle,
	          &number_of_extents,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "number_of_extents",
	 number_of_extents,
	 0 );

	/* Test error cases
	 */
	result = libphdi_handle_get_number_of_extents(
	          NULL,
	          &number_of_extents,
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

/* Tests the libphdi_handle_get_number_of_snapshots function
 * Returns 1 if successful or 0 if not
 */
int phdi_test_handle_get_number_of_snapshots(
      libphdi_handle_t *handle )
{
	libcerror_error_t *error = NULL;
	int number_of_snapshots  = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = libphdi_handle_get_number_of_snapshots(
	          handle,
	          &number_of_snapshots,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "number_of_snapshots",
	 number_of_snapshots,
	 0 );

	/* Test error cases
	 */
	result = libphdi_handle_get_number_of_snapshots(
	          NULL,
	          &number_of_snapshots,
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

/* Tests the libphdi_handle_get_extent_descriptor_by_index function
 * Returns 1 if successful or 0 if not
 */
int phdi_test_handle_get_extent_descriptor_by_index(
      libphdi_handle_t *handle )
{
	libphdi_extent_descriptor_t *extent_descriptor = NULL;
	libcerror_error_t *error                       = NULL;
	int result                                     = 0;

	/* Test error cases
	 */
	result = libphdi_handle_get_extent_descriptor_by_index(
	          NULL,
	          0,
	          &extent_descriptor,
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

	result = libphdi_handle_get_extent_descriptor_by_index(
	          handle,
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

	extent_descriptor = (libphdi_extent_descriptor_t *) 0x12345678UL;

	result = libphdi_handle_get_extent_descriptor_by_index(
	          handle,
	          0,
	          &extent_descriptor,
	          &error );

	extent_descriptor = NULL;

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	PHDI_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libphdi_handle_get_extent_descriptor_by_index(
	          handle,
	          0,
	          &extent_descriptor,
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

	PHDI_TEST_ASSERT_IS_NULL(
	 "extent_descriptor",
	 extent_descriptor );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( extent_descriptor != NULL )
	{
		libphdi_extent_descriptor_free(
		 &extent_descriptor,
		 NULL );
	}
	return( 0 );
}

/* Tests the libphdi_handle_get_snapshot_by_index function
 * Returns 1 if successful or 0 if not
 */
int phdi_test_handle_get_snapshot_by_index(
      libphdi_handle_t *handle )
{
	libphdi_snapshot_t *snapshot = NULL;
	libcerror_error_t *error     = NULL;
	int result                   = 0;

	/* Test error cases
	 */
	result = libphdi_handle_get_snapshot_by_index(
	          NULL,
	          0,
	          &snapshot,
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

	result = libphdi_handle_get_snapshot_by_index(
	          handle,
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

	snapshot = (libphdi_snapshot_t *) 0x12345678UL;

	result = libphdi_handle_get_snapshot_by_index(
	          handle,
	          0,
	          &snapshot,
	          &error );

	snapshot = NULL;

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	PHDI_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libphdi_handle_get_snapshot_by_index(
	          handle,
	          0,
	          &snapshot,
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

	PHDI_TEST_ASSERT_IS_NULL(
	 "snapshot",
	 snapshot );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( snapshot != NULL )
	{
		libphdi_snapshot_free(
		 &snapshot,
		 NULL );
	}
	return( 0 );
}

/* Tests the libphdi_handle_set_maximum_number_of_open_handles function
 * Returns 1 if successful or 0 if not
 */
int phdi_test_handle_set_maximum_number_of_open_handles(
      libphdi_handle_t *handle )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = libphdi_handle_set_maximum_number_of_open_handles(
	          handle,
	          1,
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
	result = libphdi_handle_set_maximum_number_of_open_handles(
	          NULL,
	          1,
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

/* Tests the libphdi_handle_get_utf8_name_size function
 * Returns 1 if successful or 0 if not
 */
int phdi_test_handle_get_utf8_name_size(
      libphdi_handle_t *handle )
{
	libcerror_error_t *error = NULL;
	size_t utf8_string_size  = 0;
	int result               = 0;

	/* Test error cases
	 */
	result = libphdi_handle_get_utf8_name_size(
	          NULL,
	          &utf8_string_size,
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

	/* An initialized but not opened handle has no disk parameters
	 * hence the name is not available
	 */
	result = libphdi_handle_get_utf8_name_size(
	          handle,
	          &utf8_string_size,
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

/* Tests the libphdi_handle_get_utf8_name function
 * Returns 1 if successful or 0 if not
 */
int phdi_test_handle_get_utf8_name(
      libphdi_handle_t *handle )
{
	uint8_t utf8_string[ 16 ];

	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libphdi_handle_get_utf8_name(
	          NULL,
	          utf8_string,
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

	/* An initialized but not opened handle has no disk parameters
	 * hence the name is not available
	 */
	result = libphdi_handle_get_utf8_name(
	          handle,
	          utf8_string,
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libphdi_handle_get_utf16_name_size function
 * Returns 1 if successful or 0 if not
 */
int phdi_test_handle_get_utf16_name_size(
      libphdi_handle_t *handle )
{
	libcerror_error_t *error = NULL;
	size_t utf16_string_size = 0;
	int result               = 0;

	/* Test error cases
	 */
	result = libphdi_handle_get_utf16_name_size(
	          NULL,
	          &utf16_string_size,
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

	/* An initialized but not opened handle has no disk parameters
	 * hence the name is not available
	 */
	result = libphdi_handle_get_utf16_name_size(
	          handle,
	          &utf16_string_size,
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

/* Tests the libphdi_handle_get_utf16_name function
 * Returns 1 if successful or 0 if not
 */
int phdi_test_handle_get_utf16_name(
      libphdi_handle_t *handle )
{
	uint16_t utf16_string[ 16 ];

	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libphdi_handle_get_utf16_name(
	          NULL,
	          utf16_string,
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

	/* An initialized but not opened handle has no disk parameters
	 * hence the name is not available
	 */
	result = libphdi_handle_get_utf16_name(
	          handle,
	          utf16_string,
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libphdi_handle_set_extent_data_files_path function
 * Returns 1 if successful or 0 if not
 */
int phdi_test_handle_set_extent_data_files_path(
     libphdi_handle_t *handle )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = libphdi_handle_set_extent_data_files_path(
	          handle,
	          "test",
	          4,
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
	result = libphdi_handle_set_extent_data_files_path(
	          NULL,
	          "test",
	          4,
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

	result = libphdi_handle_set_extent_data_files_path(
	          handle,
	          NULL,
	          4,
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

#if defined( HAVE_WIDE_CHARACTER_TYPE )

/* Tests the libphdi_handle_set_extent_data_files_path_wide function
 * Returns 1 if successful or 0 if not
 */
int phdi_test_handle_set_extent_data_files_path_wide(
     libphdi_handle_t *handle )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = libphdi_handle_set_extent_data_files_path_wide(
	          handle,
	          L"test",
	          4,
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
	result = libphdi_handle_set_extent_data_files_path_wide(
	          NULL,
	          L"test",
	          4,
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

	result = libphdi_handle_set_extent_data_files_path_wide(
	          handle,
	          NULL,
	          4,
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

#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

const char *phdi_test_handle_expanding_xml_data =
	"<?xml version='1.0' encoding='UTF-8'?>\n"
	"<Parallels_disk_image Version=\"1.0\">\n"
	"    <Disk_Parameters>\n"
	"        <Disk_size>4</Disk_size>\n"
	"        <Cylinders>1</Cylinders>\n"
	"        <Heads>1</Heads>\n"
	"        <Sectors>4</Sectors>\n"
	"        <Padding>0</Padding>\n"
	"        <Name>synth_exp</Name>\n"
	"        <LogicSectorSize>512</LogicSectorSize>\n"
	"        <PhysicalSectorSize>4096</PhysicalSectorSize>\n"
	"    </Disk_Parameters>\n"
	"    <StorageData>\n"
	"        <Storage>\n"
	"            <Start>0</Start>\n"
	"            <End>4</End>\n"
	"            <Blocksize>2048</Blocksize>\n"
	"            <Image>\n"
	"                <GUID>{11111111-2222-3333-4444-555555555555}</GUID>\n"
	"                <Type>Compressed</Type>\n"
	"                <File>child.hds</File>\n"
	"            </Image>\n"
	"            <Image>\n"
	"                <GUID>{5fbaabe3-6958-40ff-92a7-860e329aab41}</GUID>\n"
	"                <Type>Compressed</Type>\n"
	"                <File>parent.hds</File>\n"
	"            </Image>\n"
	"        </Storage>\n"
	"    </StorageData>\n"
	"    <Snapshots>\n"
	"        <Shot>\n"
	"            <GUID>{11111111-2222-3333-4444-555555555555}</GUID>\n"
	"            <ParentGUID>{5fbaabe3-6958-40ff-92a7-860e329aab41}</ParentGUID>\n"
	"        </Shot>\n"
	"        <Shot>\n"
	"            <GUID>{5fbaabe3-6958-40ff-92a7-860e329aab41}</GUID>\n"
	"            <ParentGUID>{00000000-0000-0000-0000-000000000000}</ParentGUID>\n"
	"        </Shot>\n"
	"    </Snapshots>\n"
	"</Parallels_disk_image>\n";

const char *phdi_test_handle_fixed_xml_data =
	"<?xml version='1.0' encoding='UTF-8'?>\n"
	"<Parallels_disk_image Version=\"1.0\">\n"
	"    <Disk_Parameters>\n"
	"        <Disk_size>4</Disk_size>\n"
	"        <Name>synth_fix</Name>\n"
	"    </Disk_Parameters>\n"
	"    <StorageData>\n"
	"        <Storage>\n"
	"            <Start>0</Start>\n"
	"            <End>4</End>\n"
	"            <Blocksize>2048</Blocksize>\n"
	"            <Image>\n"
	"                <GUID>{5fbaabe3-6958-40ff-92a7-860e329aab41}</GUID>\n"
	"                <Type>Plain</Type>\n"
	"                <File>plain.hds</File>\n"
	"            </Image>\n"
	"        </Storage>\n"
	"    </StorageData>\n"
	"    <Snapshots>\n"
	"        <Shot>\n"
	"            <GUID>{5fbaabe3-6958-40ff-92a7-860e329aab41}</GUID>\n"
	"            <ParentGUID>{00000000-0000-0000-0000-000000000000}</ParentGUID>\n"
	"        </Shot>\n"
	"    </Snapshots>\n"
	"</Parallels_disk_image>\n";

/* Tests handle reading and seeking on a synthetic expanding disk with snapshots
 * Returns 1 if successful or 0 if not
 */
int phdi_test_handle_synthetic_expanding(
     void )
{
	uint8_t child_image[ 1024 ];
	uint8_t parent_image[ 1024 ];
	uint8_t read_buffer[ 2048 ];
	uint8_t utf8_name[ 32 ];
	uint16_t utf16_name[ 32 ];

	libbfio_handle_t *child_io_handle              = NULL;
	libbfio_handle_t *parent_io_handle             = NULL;
	libbfio_handle_t *xml_io_handle                = NULL;
	libbfio_pool_t *file_io_pool                   = NULL;
	libcerror_error_t *error                       = NULL;
	libphdi_extent_descriptor_t *extent_descriptor = NULL;
	libphdi_handle_t *handle                       = NULL;
	libphdi_snapshot_t *snapshot                   = NULL;
	size64_t media_size                            = 0;
	size_t name_size                               = 0;
	ssize_t read_count                             = 0;
	off64_t offset                                 = 0;
	int entry_index                                = 0;
	int number_of_extents                          = 0;
	int number_of_snapshots                        = 0;
	int result                                     = 0;

	/* Build synthetic sparse child and parent images (block_size = 1 sector = 512 bytes)
	 */
	if( memory_set(
	     child_image,
	     0,
	     1024 ) == NULL )
	{
		goto on_error;
	}
	if( memory_copy(
	     child_image,
	     "WithoutFreeSpace",
	     16 ) == NULL )
	{
		goto on_error;
	}
	byte_stream_copy_from_uint32_little_endian(
	 &( child_image[ 16 ] ),
	 2 );
	byte_stream_copy_from_uint32_little_endian(
	 &( child_image[ 28 ] ),
	 1 );
	byte_stream_copy_from_uint32_little_endian(
	 &( child_image[ 32 ] ),
	 4 );
	byte_stream_copy_from_uint64_little_endian(
	 &( child_image[ 36 ] ),
	 (uint64_t) 4 );
	byte_stream_copy_from_uint32_little_endian(
	 &( child_image[ 48 ] ),
	 1 );
	/* Child BAT: block 2 -> sector 1
	 */
	byte_stream_copy_from_uint32_little_endian(
	 &( child_image[ 64 + 8 ] ),
	 1 );
	if( memory_set(
	     &( child_image[ 512 ] ),
	     'C',
	     512 ) == NULL )
	{
		goto on_error;
	}
	if( memory_copy(
	     parent_image,
	     child_image,
	     64 ) == NULL )
	{
		goto on_error;
	}
	if( memory_set(
	     &( parent_image[ 64 ] ),
	     0,
	     1024 - 64 ) == NULL )
	{
		goto on_error;
	}
	/* Parent BAT: block 0 -> sector 1
	 */
	byte_stream_copy_from_uint32_little_endian(
	 &( parent_image[ 64 ] ),
	 1 );
	if( memory_set(
	     &( parent_image[ 512 ] ),
	     'P',
	     512 ) == NULL )
	{
		goto on_error;
	}
	/* Initialize handle and open XML from memory
	 */
	result = libphdi_handle_initialize(
	          &handle,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = phdi_test_open_file_io_handle(
	          &xml_io_handle,
	          (uint8_t *) phdi_test_handle_expanding_xml_data,
	          narrow_string_length(
	           phdi_test_handle_expanding_xml_data ),
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libphdi_handle_open_file_io_handle(
	          handle,
	          xml_io_handle,
	          LIBPHDI_OPEN_READ,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Create file IO pool for child (entry 0) and parent (entry 1)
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
	          &child_io_handle,
	          child_image,
	          1024,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfio_pool_append_handle(
	          file_io_pool,
	          &entry_index,
	          child_io_handle,
	          LIBBFIO_OPEN_READ,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	child_io_handle = NULL;

	result = phdi_test_open_file_io_handle(
	          &parent_io_handle,
	          parent_image,
	          1024,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfio_pool_append_handle(
	          file_io_pool,
	          &entry_index,
	          parent_io_handle,
	          LIBBFIO_OPEN_READ,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	parent_io_handle = NULL;

	result = libphdi_handle_open_extent_data_files_file_io_pool(
	          handle,
	          file_io_pool,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test metadata getters
	 */
	result = libphdi_handle_get_media_size(
	          handle,
	          &media_size,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_EQUAL_UINT64(
	 "media_size",
	 media_size,
	 (uint64_t) 2048 );

	result = libphdi_handle_get_utf8_name_size(
	          handle,
	          &name_size,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_EQUAL_SIZE(
	 "name_size",
	 name_size,
	 (size_t) 10 );

	result = libphdi_handle_get_utf8_name(
	          handle,
	          utf8_name,
	          32,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libphdi_handle_get_utf16_name_size(
	          handle,
	          &name_size,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_EQUAL_SIZE(
	 "name_size",
	 name_size,
	 (size_t) 10 );

	result = libphdi_handle_get_utf16_name(
	          handle,
	          utf16_name,
	          32,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libphdi_handle_get_number_of_extents(
	          handle,
	          &number_of_extents,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "number_of_extents",
	 number_of_extents,
	 1 );

	result = libphdi_handle_get_extent_descriptor_by_index(
	          handle,
	          0,
	          &extent_descriptor,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libphdi_extent_descriptor_free(
	          &extent_descriptor,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libphdi_handle_get_number_of_snapshots(
	          handle,
	          &number_of_snapshots,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "number_of_snapshots",
	 number_of_snapshots,
	 2 );

	result = libphdi_handle_get_snapshot_by_index(
	          handle,
	          0,
	          &snapshot,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libphdi_snapshot_free(
	          &snapshot,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test reading all 2048 bytes across parent block, sparse block, child block, sparse block
	 */
	read_count = libphdi_handle_read_buffer(
	              handle,
	              read_buffer,
	              2048,
	              &error );

	PHDI_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 2048 );

	PHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	PHDI_TEST_ASSERT_EQUAL_UINT8(
	 "read_buffer[ 0 ]",
	 read_buffer[ 0 ],
	 (uint8_t) 'P' );

	PHDI_TEST_ASSERT_EQUAL_UINT8(
	 "read_buffer[ 512 ]",
	 read_buffer[ 512 ],
	 (uint8_t) 0 );

	PHDI_TEST_ASSERT_EQUAL_UINT8(
	 "read_buffer[ 1024 ]",
	 read_buffer[ 1024 ],
	 (uint8_t) 'C' );

	PHDI_TEST_ASSERT_EQUAL_UINT8(
	 "read_buffer[ 1536 ]",
	 read_buffer[ 1536 ],
	 (uint8_t) 0 );

	/* Test reading at EOF returns 0
	 */
	read_count = libphdi_handle_read_buffer(
	              handle,
	              read_buffer,
	              64,
	              &error );

	PHDI_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 0 );

	/* Test seek_offset and get_offset
	 */
	offset = libphdi_handle_seek_offset(
	          handle,
	          512,
	          SEEK_SET,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) 512 );

	offset = libphdi_handle_seek_offset(
	          handle,
	          512,
	          SEEK_CUR,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) 1024 );

	offset = libphdi_handle_seek_offset(
	          handle,
	          -512,
	          SEEK_END,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) 1536 );

	result = libphdi_handle_get_offset(
	          handle,
	          &offset,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) 1536 );

	/* Test read_buffer_at_offset
	 */
	read_count = libphdi_handle_read_buffer_at_offset(
	              handle,
	              read_buffer,
	              64,
	              1024,
	              &error );

	PHDI_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 64 );

	PHDI_TEST_ASSERT_EQUAL_UINT8(
	 "read_buffer[ 0 ]",
	 read_buffer[ 0 ],
	 (uint8_t) 'C' );

	/* Test signal_abort and close
	 */
	result = libphdi_handle_signal_abort(
	          handle,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libphdi_handle_close(
	          handle,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libphdi_handle_free(
	          &handle,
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

	result = phdi_test_close_file_io_handle(
	          &xml_io_handle,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( extent_descriptor != NULL )
	{
		libphdi_extent_descriptor_free(
		 &extent_descriptor,
		 NULL );
	}
	if( snapshot != NULL )
	{
		libphdi_snapshot_free(
		 &snapshot,
		 NULL );
	}
	if( child_io_handle != NULL )
	{
		libbfio_handle_free(
		 &child_io_handle,
		 NULL );
	}
	if( parent_io_handle != NULL )
	{
		libbfio_handle_free(
		 &parent_io_handle,
		 NULL );
	}
	if( handle != NULL )
	{
		libphdi_handle_free(
		 &handle,
		 NULL );
	}
	if( file_io_pool != NULL )
	{
		libbfio_pool_free(
		 &file_io_pool,
		 NULL );
	}
	if( xml_io_handle != NULL )
	{
		libbfio_handle_free(
		 &xml_io_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests handle reading on a synthetic fixed (plain) disk
 * Returns 1 if successful or 0 if not
 */
int phdi_test_handle_synthetic_fixed(
     void )
{
	uint8_t plain_image[ 2048 ];
	uint8_t read_buffer[ 2048 ];

	libbfio_handle_t *plain_io_handle = NULL;
	libbfio_handle_t *xml_io_handle   = NULL;
	libbfio_pool_t *file_io_pool      = NULL;
	libcerror_error_t *error          = NULL;
	libphdi_handle_t *handle          = NULL;
	ssize_t read_count                = 0;
	int entry_index                   = 0;
	int result                        = 0;

	if( memory_set(
	     plain_image,
	     'F',
	     2048 ) == NULL )
	{
		goto on_error;
	}
	result = libphdi_handle_initialize(
	          &handle,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = phdi_test_open_file_io_handle(
	          &xml_io_handle,
	          (uint8_t *) phdi_test_handle_fixed_xml_data,
	          narrow_string_length(
	           phdi_test_handle_fixed_xml_data ),
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libphdi_handle_open_file_io_handle(
	          handle,
	          xml_io_handle,
	          LIBPHDI_OPEN_READ,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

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
	          &plain_io_handle,
	          plain_image,
	          2048,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfio_pool_append_handle(
	          file_io_pool,
	          &entry_index,
	          plain_io_handle,
	          LIBBFIO_OPEN_READ,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	plain_io_handle = NULL;

	result = libphdi_handle_open_extent_data_files_file_io_pool(
	          handle,
	          file_io_pool,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	read_count = libphdi_handle_read_buffer_at_offset(
	              handle,
	              read_buffer,
	              1024,
	              512,
	              &error );

	PHDI_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 1024 );

	PHDI_TEST_ASSERT_EQUAL_UINT8(
	 "read_buffer[ 0 ]",
	 read_buffer[ 0 ],
	 (uint8_t) 'F' );

	result = libphdi_handle_close(
	          handle,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libphdi_handle_free(
	          &handle,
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

	result = phdi_test_close_file_io_handle(
	          &xml_io_handle,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( plain_io_handle != NULL )
	{
		libbfio_handle_free(
		 &plain_io_handle,
		 NULL );
	}
	if( handle != NULL )
	{
		libphdi_handle_free(
		 &handle,
		 NULL );
	}
	if( file_io_pool != NULL )
	{
		libbfio_pool_free(
		 &file_io_pool,
		 NULL );
	}
	if( xml_io_handle != NULL )
	{
		libbfio_handle_free(
		 &xml_io_handle,
		 NULL );
	}
	return( 0 );
}

#if defined( __GNUC__ ) && !defined( LIBPHDI_DLL_IMPORT )

/* Tests the libphdi_internal_handle_open_read,
 * libphdi_internal_handle_read_buffer_from_file_io_pool and
 * libphdi_internal_handle_seek_offset error cases
 * Returns 1 if successful or 0 if not
 */
int phdi_test_internal_handle_error_cases(
     void )
{
	uint8_t buffer[ 16 ];

	libcerror_error_t *error = NULL;
	libphdi_handle_t *handle = NULL;
	ssize_t read_count       = 0;
	off64_t offset           = 0;
	int result               = 0;

	result = libphdi_handle_initialize(
	          &handle,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libphdi_internal_handle_open_read(
	          NULL,
	          NULL,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	read_count = libphdi_internal_handle_read_buffer_from_file_io_pool(
	              NULL,
	              NULL,
	              buffer,
	              16,
	              &error );

	PHDI_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	libcerror_error_free(
	 &error );

	read_count = libphdi_internal_handle_read_buffer_from_file_io_pool(
	              (libphdi_internal_handle_t *) handle,
	              NULL,
	              buffer,
	              16,
	              &error );

	PHDI_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	libcerror_error_free(
	 &error );

	offset = libphdi_internal_handle_seek_offset(
	          NULL,
	          0,
	          SEEK_SET,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) -1 );

	libcerror_error_free(
	 &error );

	offset = libphdi_internal_handle_seek_offset(
	          (libphdi_internal_handle_t *) handle,
	          0,
	          SEEK_SET,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) -1 );

	libcerror_error_free(
	 &error );

	result = libphdi_handle_free(
	          &handle,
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
	if( handle != NULL )
	{
		libphdi_handle_free(
		 &handle,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( __GNUC__ ) && !defined( LIBPHDI_DLL_IMPORT ) */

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
	libbfio_handle_t *file_io_handle = NULL;
	libcerror_error_t *error         = NULL;
	libphdi_handle_t *handle         = NULL;
	system_character_t *source       = NULL;
	system_integer_t option          = 0;
	size_t string_length             = 0;
	int result                       = 0;

	while( ( option = phdi_test_getopt(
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
	if( optind < argc )
	{
		source = argv[ optind ];
	}
#if defined( HAVE_DEBUG_OUTPUT ) && defined( PHDI_TEST_HANDLE_VERBOSE )
	libphdi_notify_set_verbose(
	 1 );
	libphdi_notify_set_stream(
	 stderr,
	 NULL );
#endif

	PHDI_TEST_RUN(
	 "libphdi_handle_initialize",
	 phdi_test_handle_initialize );

	PHDI_TEST_RUN(
	 "libphdi_handle_free",
	 phdi_test_handle_free );

#if !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 )
	if( source != NULL )
	{
		result = libbfio_file_initialize(
		          &file_io_handle,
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

		string_length = system_string_length(
		                 source );

#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
		result = libbfio_file_set_name_wide(
		          file_io_handle,
		          source,
		          string_length,
		          &error );
#else
		result = libbfio_file_set_name(
		          file_io_handle,
		          source,
		          string_length,
		          &error );
#endif
		PHDI_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

	        PHDI_TEST_ASSERT_IS_NULL(
	         "error",
	         error );

		result = libphdi_check_file_signature_file_io_handle(
		          file_io_handle,
		          &error );

		PHDI_TEST_ASSERT_NOT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		PHDI_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	if( result != 0 )
	{
		PHDI_TEST_RUN_WITH_ARGS(
		 "libphdi_handle_open",
		 phdi_test_handle_open,
		 source );

#if defined( HAVE_WIDE_CHARACTER_TYPE )

		PHDI_TEST_RUN_WITH_ARGS(
		 "libphdi_handle_open_wide",
		 phdi_test_handle_open_wide,
		 source );

#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

		PHDI_TEST_RUN_WITH_ARGS(
		 "libphdi_handle_open_file_io_handle",
		 phdi_test_handle_open_file_io_handle,
		 source );

		PHDI_TEST_RUN(
		 "libphdi_handle_close",
		 phdi_test_handle_close );

		PHDI_TEST_RUN_WITH_ARGS(
		 "libphdi_handle_open_close",
		 phdi_test_handle_open_close,
		 source );

		/* Initialize handle for tests
		 */
		result = phdi_test_handle_open_source(
		          &handle,
		          source,
		          file_io_handle,
		          &error );

		PHDI_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		PHDI_TEST_ASSERT_IS_NOT_NULL(
		 "handle",
		 handle );

		PHDI_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		PHDI_TEST_RUN_WITH_ARGS(
		 "libphdi_handle_signal_abort",
		 phdi_test_handle_signal_abort,
		 handle );

		PHDI_TEST_RUN_WITH_ARGS(
		 "libphdi_handle_read_buffer",
		 phdi_test_handle_read_buffer,
		 handle );

		PHDI_TEST_RUN_WITH_ARGS(
		 "libphdi_handle_read_buffer_at_offset",
		 phdi_test_handle_read_buffer_at_offset,
		 handle );

		PHDI_TEST_RUN_WITH_ARGS(
		 "libphdi_handle_seek_offset",
		 phdi_test_handle_seek_offset,
		 handle );

		PHDI_TEST_RUN_WITH_ARGS(
		 "libphdi_handle_get_offset",
		 phdi_test_handle_get_offset,
		 handle );

		PHDI_TEST_RUN_WITH_ARGS(
		 "libphdi_handle_get_media_size",
		 phdi_test_handle_get_media_size,
		 handle );

		/* Clean up
		 */
		result = phdi_test_handle_close_source(
		          &handle,
		          &error );

		PHDI_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );

		PHDI_TEST_ASSERT_IS_NULL(
		 "handle",
		 handle );

		PHDI_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	if( file_io_handle != NULL )
	{
		result = libbfio_handle_free(
		          &file_io_handle,
		          &error );

		PHDI_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		PHDI_TEST_ASSERT_IS_NULL(
	         "file_io_handle",
	         file_io_handle );

	        PHDI_TEST_ASSERT_IS_NULL(
	         "error",
	         error );
	}
#endif /* !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 ) */

#if !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 )

	/* Initialize a handle for tests that do not require a source
	 */
	result = libphdi_handle_initialize(
	          &handle,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_IS_NOT_NULL(
	 "handle",
	 handle );

	PHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	PHDI_TEST_RUN_WITH_ARGS(
	 "libphdi_handle_get_number_of_extents",
	 phdi_test_handle_get_number_of_extents,
	 handle );

	PHDI_TEST_RUN_WITH_ARGS(
	 "libphdi_handle_get_number_of_snapshots",
	 phdi_test_handle_get_number_of_snapshots,
	 handle );

	PHDI_TEST_RUN_WITH_ARGS(
	 "libphdi_handle_get_extent_descriptor_by_index",
	 phdi_test_handle_get_extent_descriptor_by_index,
	 handle );

	PHDI_TEST_RUN_WITH_ARGS(
	 "libphdi_handle_get_snapshot_by_index",
	 phdi_test_handle_get_snapshot_by_index,
	 handle );

	PHDI_TEST_RUN_WITH_ARGS(
	 "libphdi_handle_set_maximum_number_of_open_handles",
	 phdi_test_handle_set_maximum_number_of_open_handles,
	 handle );

	PHDI_TEST_RUN_WITH_ARGS(
	 "libphdi_handle_set_extent_data_files_path",
	 phdi_test_handle_set_extent_data_files_path,
	 handle );

#if defined( HAVE_WIDE_CHARACTER_TYPE )

	PHDI_TEST_RUN_WITH_ARGS(
	 "libphdi_handle_set_extent_data_files_path_wide",
	 phdi_test_handle_set_extent_data_files_path_wide,
	 handle );

#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

	PHDI_TEST_RUN_WITH_ARGS(
	 "libphdi_handle_get_utf8_name_size",
	 phdi_test_handle_get_utf8_name_size,
	 handle );

	PHDI_TEST_RUN_WITH_ARGS(
	 "libphdi_handle_get_utf8_name",
	 phdi_test_handle_get_utf8_name,
	 handle );

	PHDI_TEST_RUN_WITH_ARGS(
	 "libphdi_handle_get_utf16_name_size",
	 phdi_test_handle_get_utf16_name_size,
	 handle );

	PHDI_TEST_RUN_WITH_ARGS(
	 "libphdi_handle_get_utf16_name",
	 phdi_test_handle_get_utf16_name,
	 handle );

	/* Clean up
	 */
	result = libphdi_handle_free(
	          &handle,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_IS_NULL(
	 "handle",
	 handle );

	PHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	PHDI_TEST_RUN(
	 "libphdi_handle_synthetic_expanding",
	 phdi_test_handle_synthetic_expanding );

	PHDI_TEST_RUN(
	 "libphdi_handle_synthetic_fixed",
	 phdi_test_handle_synthetic_fixed );

#if defined( __GNUC__ ) && !defined( LIBPHDI_DLL_IMPORT )

	PHDI_TEST_RUN(
	 "libphdi_internal_handle_error_cases",
	 phdi_test_internal_handle_error_cases );

#endif /* defined( __GNUC__ ) && !defined( LIBPHDI_DLL_IMPORT ) */

#endif /* !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 ) */

	return( EXIT_SUCCESS );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( handle != NULL )
	{
		libphdi_handle_free(
		 &handle,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	return( EXIT_FAILURE );
}

