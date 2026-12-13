/*
 * Library disk_descriptor_xml_file type test program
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

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "phdi_test_functions.h"
#include "phdi_test_libbfio.h"
#include "phdi_test_libcdata.h"
#include "phdi_test_libcerror.h"
#include "phdi_test_libphdi.h"
#include "phdi_test_macros.h"
#include "phdi_test_memory.h"
#include "phdi_test_unused.h"

#include "../libphdi/libphdi_definitions.h"
#include "../libphdi/libphdi_disk_descriptor_xml_file.h"
#include "../libphdi/libphdi_disk_parameters.h"
#include "../libphdi/libphdi_extent_values.h"
#include "../libphdi/libphdi_snapshot_values.h"
#include "../libphdi/libphdi_xml_tag.h"

#if defined( __GNUC__ ) && !defined( LIBPHDI_DLL_IMPORT )

const char *phdi_test_disk_descriptor_xml_data1 =
	"<?xml version='1.0' encoding='UTF-8'?>\n"
	"<Parallels_disk_image Version=\"1.0\">\n"
	"    <Disk_Parameters>\n"
	"        <Disk_size>839680</Disk_size>\n"
	"        <Cylinders>1640</Cylinders>\n"
	"        <Heads>16</Heads>\n"
	"        <Sectors>32</Sectors>\n"
	"        <Padding>0</Padding>\n"
	"        <Encryption>\n"
	"            <Engine>{00000000-0000-0000-0000-000000000000}</Engine>\n"
	"        </Encryption>\n"
	"        <UID>{00000000-0000-0000-0000-000000000000}</UID>\n"
	"        <Name>hfsplus</Name>\n"
	"        <Miscellaneous>\n"
	"            <CompatLevel>level2</CompatLevel>\n"
	"        </Miscellaneous>\n"
	"        <LogicSectorSize>512</LogicSectorSize>\n"
	"        <PhysicalSectorSize>4096</PhysicalSectorSize>\n"
	"    </Disk_Parameters>\n"
	"    <StorageData>\n"
	"        <Storage>\n"
	"            <Start>0</Start>\n"
	"            <End>839680</End>\n"
	"            <Blocksize>2048</Blocksize>\n"
	"            <Image>\n"
	"                <GUID>{5fbaabe3-6958-40ff-92a7-860e329aab41}</GUID>\n"
	"                <Type>Compressed</Type>\n"
	"                <File>hfsplus.hdd.0.{5fbaabe3-6958-40ff-92a7-860e329aab41}.hds</File>\n"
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

const char *phdi_test_disk_descriptor_xml_data_plain =
	"<?xml version='1.0' encoding='UTF-8'?>\n"
	"<Parallels_disk_image Version=\"1.0\">\n"
	"    <Disk_Parameters>\n"
	"        <Disk_size>2048</Disk_size>\n"
	"    </Disk_Parameters>\n"
	"    <StorageData>\n"
	"        <Storage>\n"
	"            <Start>0</Start>\n"
	"            <End>2048</End>\n"
	"            <Blocksize>2048</Blocksize>\n"
	"            <Image>\n"
	"                <GUID>{5fbaabe3-6958-40ff-92a7-860e329aab41}</GUID>\n"
	"                <Type>Plain</Type>\n"
	"                <File>plain.hdd.0.{5fbaabe3-6958-40ff-92a7-860e329aab41}.hds</File>\n"
	"            </Image>\n"
	"        </Storage>\n"
	"    </StorageData>\n"
	"</Parallels_disk_image>\n";

/* Helper to read an XML string into a disk descriptor XML file
 * Returns 1 if successful or -1 on error
 */
int phdi_test_disk_descriptor_xml_file_read_string(
     libphdi_disk_descriptor_xml_file_t *disk_descriptor_xml_file,
     const char *xml_string,
     libcerror_error_t **error )
{
	uint8_t *buffer = NULL;
	size_t length   = 0;
	int result      = 0;

	length = narrow_string_length(
	          xml_string );

	buffer = (uint8_t *) memory_allocate(
	                      length + 2 );

	if( buffer == NULL )
	{
		return( -1 );
	}
	if( memory_copy(
	     buffer,
	     xml_string,
	     length ) == NULL )
	{
		memory_free(
		 buffer );

		return( -1 );
	}

	buffer[ length ]     = 0;
	buffer[ length + 1 ] = 0;

	result = libphdi_disk_descriptor_xml_file_read_data(
	          disk_descriptor_xml_file,
	          buffer,
	          length + 2,
	          error );

	memory_free(
	 buffer );

	return( result );
}

/* Tests the libphdi_disk_descriptor_xml_file_initialize function
 * Returns 1 if successful or 0 if not
 */
int phdi_test_disk_descriptor_xml_file_initialize(
     void )
{
	libcerror_error_t *error                                     = NULL;
	libphdi_disk_descriptor_xml_file_t *disk_descriptor_xml_file = NULL;
	int result                                                   = 0;

#if defined( HAVE_PHDI_TEST_MEMORY )
	int number_of_malloc_fail_tests                              = 1;
	int number_of_memset_fail_tests                              = 1;
	int test_number                                              = 0;
#endif

	/* Test regular cases
	 */
	result = libphdi_disk_descriptor_xml_file_initialize(
	          &disk_descriptor_xml_file,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_IS_NOT_NULL(
	 "disk_descriptor_xml_file",
	 disk_descriptor_xml_file );

	PHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libphdi_disk_descriptor_xml_file_free(
	          &disk_descriptor_xml_file,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_IS_NULL(
	 "disk_descriptor_xml_file",
	 disk_descriptor_xml_file );

	PHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libphdi_disk_descriptor_xml_file_initialize(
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

	disk_descriptor_xml_file = (libphdi_disk_descriptor_xml_file_t *) 0x12345678UL;

	result = libphdi_disk_descriptor_xml_file_initialize(
	          &disk_descriptor_xml_file,
	          &error );

	disk_descriptor_xml_file = NULL;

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
		/* Test libphdi_disk_descriptor_xml_file_initialize with malloc failing
		 */
		phdi_test_malloc_attempts_before_fail = test_number;

		result = libphdi_disk_descriptor_xml_file_initialize(
		          &disk_descriptor_xml_file,
		          &error );

		if( phdi_test_malloc_attempts_before_fail != -1 )
		{
			phdi_test_malloc_attempts_before_fail = -1;

			if( disk_descriptor_xml_file != NULL )
			{
				libphdi_disk_descriptor_xml_file_free(
				 &disk_descriptor_xml_file,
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
			 "disk_descriptor_xml_file",
			 disk_descriptor_xml_file );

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
		/* Test libphdi_disk_descriptor_xml_file_initialize with memset failing
		 */
		phdi_test_memset_attempts_before_fail = test_number;

		result = libphdi_disk_descriptor_xml_file_initialize(
		          &disk_descriptor_xml_file,
		          &error );

		if( phdi_test_memset_attempts_before_fail != -1 )
		{
			phdi_test_memset_attempts_before_fail = -1;

			if( disk_descriptor_xml_file != NULL )
			{
				libphdi_disk_descriptor_xml_file_free(
				 &disk_descriptor_xml_file,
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
			 "disk_descriptor_xml_file",
			 disk_descriptor_xml_file );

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
	if( disk_descriptor_xml_file != NULL )
	{
		libphdi_disk_descriptor_xml_file_free(
		 &disk_descriptor_xml_file,
		 NULL );
	}
	return( 0 );
}

/* Tests the libphdi_disk_descriptor_xml_file_free function
 * Returns 1 if successful or 0 if not
 */
int phdi_test_disk_descriptor_xml_file_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libphdi_disk_descriptor_xml_file_free(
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

/* Tests the libphdi_disk_descriptor_xml_file_read_data function
 * Returns 1 if successful or 0 if not
 */
int phdi_test_disk_descriptor_xml_file_read_data(
     void )
{
	uint8_t dummy_data[ 4 ];

	libcerror_error_t *error                                     = NULL;
	libphdi_disk_descriptor_xml_file_t *disk_descriptor_xml_file = NULL;
	int result                                                   = 0;

	if( memory_set(
	     dummy_data,
	     0,
	     4 ) == NULL )
	{
		goto on_error;
	}

	/* Initialize test
	 */
	result = libphdi_disk_descriptor_xml_file_initialize(
	          &disk_descriptor_xml_file,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_IS_NOT_NULL(
	 "disk_descriptor_xml_file",
	 disk_descriptor_xml_file );

	PHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases before reading
	 */
	result = libphdi_disk_descriptor_xml_file_read_data(
	          NULL,
	          dummy_data,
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

	result = libphdi_disk_descriptor_xml_file_read_data(
	          disk_descriptor_xml_file,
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

	result = libphdi_disk_descriptor_xml_file_read_data(
	          disk_descriptor_xml_file,
	          dummy_data,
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

	result = libphdi_disk_descriptor_xml_file_read_data(
	          disk_descriptor_xml_file,
	          dummy_data,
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

	/* Test with malformed XML
	 */
	result = phdi_test_disk_descriptor_xml_file_read_string(
	          disk_descriptor_xml_file,
	          "<Invalid>",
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

	/* Test with unsupported root tag
	 */
	result = phdi_test_disk_descriptor_xml_file_read_string(
	          disk_descriptor_xml_file,
	          "<?xml version='1.0' encoding='UTF-8'?>\n<Other_root></Other_root>\n",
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

	/* Test regular cases
	 */
	result = phdi_test_disk_descriptor_xml_file_read_string(
	          disk_descriptor_xml_file,
	          phdi_test_disk_descriptor_xml_data1,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	PHDI_TEST_ASSERT_IS_NOT_NULL(
	 "disk_descriptor_xml_file->root_tag",
	 disk_descriptor_xml_file->root_tag );

	PHDI_TEST_ASSERT_IS_NOT_NULL(
	 "disk_descriptor_xml_file->disk_parameters_tag",
	 disk_descriptor_xml_file->disk_parameters_tag );

	PHDI_TEST_ASSERT_IS_NOT_NULL(
	 "disk_descriptor_xml_file->storage_data_tag",
	 disk_descriptor_xml_file->storage_data_tag );

	PHDI_TEST_ASSERT_IS_NOT_NULL(
	 "disk_descriptor_xml_file->snapshots_tag",
	 disk_descriptor_xml_file->snapshots_tag );

	/* Test reading again when root tag is already set
	 */
	result = libphdi_disk_descriptor_xml_file_read_data(
	          disk_descriptor_xml_file,
	          dummy_data,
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

	/* Clean up
	 */
	result = libphdi_disk_descriptor_xml_file_free(
	          &disk_descriptor_xml_file,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_IS_NULL(
	 "disk_descriptor_xml_file",
	 disk_descriptor_xml_file );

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
	if( disk_descriptor_xml_file != NULL )
	{
		libphdi_disk_descriptor_xml_file_free(
		 &disk_descriptor_xml_file,
		 NULL );
	}
	return( 0 );
}

/* Tests the libphdi_disk_descriptor_xml_file_read_file_io_handle function
 * Returns 1 if successful or 0 if not
 */
int phdi_test_disk_descriptor_xml_file_read_file_io_handle(
     void )
{
	uint8_t small_data[ 1 ];

	libbfio_handle_t *file_io_handle                             = NULL;
	libcerror_error_t *error                                     = NULL;
	libphdi_disk_descriptor_xml_file_t *disk_descriptor_xml_file = NULL;
	size_t xml_length                                            = 0;
	int result                                                   = 0;

	small_data[ 0 ] = '<';

	/* Initialize test
	 */
	result = libphdi_disk_descriptor_xml_file_initialize(
	          &disk_descriptor_xml_file,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_IS_NOT_NULL(
	 "disk_descriptor_xml_file",
	 disk_descriptor_xml_file );

	PHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	xml_length = narrow_string_length(
	              phdi_test_disk_descriptor_xml_data1 );

	result = phdi_test_open_file_io_handle(
	          &file_io_handle,
	          (uint8_t *) phdi_test_disk_descriptor_xml_data1,
	          xml_length,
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

	/* Test regular cases
	 */
	result = libphdi_disk_descriptor_xml_file_read_file_io_handle(
	          disk_descriptor_xml_file,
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
	result = libphdi_disk_descriptor_xml_file_read_file_io_handle(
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

	result = libphdi_disk_descriptor_xml_file_read_file_io_handle(
	          disk_descriptor_xml_file,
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

	result = libphdi_disk_descriptor_xml_file_free(
	          &disk_descriptor_xml_file,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test with file size too small
	 */
	result = libphdi_disk_descriptor_xml_file_initialize(
	          &disk_descriptor_xml_file,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = phdi_test_open_file_io_handle(
	          &file_io_handle,
	          small_data,
	          1,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libphdi_disk_descriptor_xml_file_read_file_io_handle(
	          disk_descriptor_xml_file,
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

	/* Clean up
	 */
	result = libphdi_disk_descriptor_xml_file_free(
	          &disk_descriptor_xml_file,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_IS_NULL(
	 "disk_descriptor_xml_file",
	 disk_descriptor_xml_file );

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
	if( disk_descriptor_xml_file != NULL )
	{
		libphdi_disk_descriptor_xml_file_free(
		 &disk_descriptor_xml_file,
		 NULL );
	}
	return( 0 );
}

/* Tests the libphdi_disk_descriptor_xml_file_get_disk_parameters function
 * Returns 1 if successful or 0 if not
 */
int phdi_test_disk_descriptor_xml_file_get_disk_parameters(
     void )
{
	libcerror_error_t *error                                     = NULL;
	libphdi_disk_descriptor_xml_file_t *disk_descriptor_xml_file = NULL;
	libphdi_disk_parameters_t *disk_parameters                   = NULL;
	int result                                                   = 0;

	/* Initialize test
	 */
	result = libphdi_disk_descriptor_xml_file_initialize(
	          &disk_descriptor_xml_file,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_IS_NOT_NULL(
	 "disk_descriptor_xml_file",
	 disk_descriptor_xml_file );

	PHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = phdi_test_disk_descriptor_xml_file_read_string(
	          disk_descriptor_xml_file,
	          phdi_test_disk_descriptor_xml_data1,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libphdi_disk_parameters_initialize(
	          &disk_parameters,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_IS_NOT_NULL(
	 "disk_parameters",
	 disk_parameters );

	PHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libphdi_disk_descriptor_xml_file_get_disk_parameters(
	          disk_descriptor_xml_file,
	          disk_parameters,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	PHDI_TEST_ASSERT_EQUAL_UINT64(
	 "disk_parameters->media_size",
	 disk_parameters->media_size,
	 (uint64_t) 839680 * 512 );

	PHDI_TEST_ASSERT_EQUAL_UINT32(
	 "disk_parameters->number_of_cylinders",
	 disk_parameters->number_of_cylinders,
	 1640 );

	PHDI_TEST_ASSERT_EQUAL_UINT32(
	 "disk_parameters->number_of_heads",
	 disk_parameters->number_of_heads,
	 16 );

	PHDI_TEST_ASSERT_EQUAL_UINT64(
	 "disk_parameters->number_of_sectors",
	 disk_parameters->number_of_sectors,
	 (uint64_t) 32 );

	/* Test error cases
	 */
	result = libphdi_disk_descriptor_xml_file_get_disk_parameters(
	          NULL,
	          disk_parameters,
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

	result = libphdi_disk_descriptor_xml_file_get_disk_parameters(
	          disk_descriptor_xml_file,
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
	result = libphdi_disk_parameters_free(
	          &disk_parameters,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libphdi_disk_descriptor_xml_file_free(
	          &disk_descriptor_xml_file,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_IS_NULL(
	 "disk_descriptor_xml_file",
	 disk_descriptor_xml_file );

	PHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test unsupported parameter values
	 */
	result = libphdi_disk_descriptor_xml_file_initialize(
	          &disk_descriptor_xml_file,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libphdi_disk_parameters_initialize(
	          &disk_parameters,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = phdi_test_disk_descriptor_xml_file_read_string(
	          disk_descriptor_xml_file,
	          "<?xml version='1.0' encoding='UTF-8'?>\n"
	          "<Parallels_disk_image><Disk_Parameters>"
	          "<LogicSectorSize>1024</LogicSectorSize>"
	          "</Disk_Parameters></Parallels_disk_image>\n",
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libphdi_disk_descriptor_xml_file_get_disk_parameters(
	          disk_descriptor_xml_file,
	          disk_parameters,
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

	result = libphdi_disk_descriptor_xml_file_free(
	          &disk_descriptor_xml_file,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libphdi_disk_parameters_free(
	          &disk_parameters,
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
	if( disk_parameters != NULL )
	{
		libphdi_disk_parameters_free(
		 &disk_parameters,
		 NULL );
	}
	if( disk_descriptor_xml_file != NULL )
	{
		libphdi_disk_descriptor_xml_file_free(
		 &disk_descriptor_xml_file,
		 NULL );
	}
	return( 0 );
}

/* Tests the libphdi_disk_descriptor_xml_file_get_disk_type function
 * Returns 1 if successful or 0 if not
 */
int phdi_test_disk_descriptor_xml_file_get_disk_type(
     void )
{
	libcdata_array_t *extent_values_array                        = NULL;
	libcerror_error_t *error                                     = NULL;
	libphdi_disk_descriptor_xml_file_t *disk_descriptor_xml_file = NULL;
	int disk_type                                                = 0;
	int result                                                   = 0;

	/* Initialize test
	 */
	result = libphdi_disk_descriptor_xml_file_initialize(
	          &disk_descriptor_xml_file,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = phdi_test_disk_descriptor_xml_file_read_string(
	          disk_descriptor_xml_file,
	          phdi_test_disk_descriptor_xml_data1,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libcdata_array_initialize(
	          &extent_values_array,
	          0,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libphdi_disk_descriptor_xml_file_get_storage_data(
	          disk_descriptor_xml_file,
	          extent_values_array,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test regular cases
	 */
	result = libphdi_disk_descriptor_xml_file_get_disk_type(
	          disk_descriptor_xml_file,
	          &disk_type,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "disk_type",
	 disk_type,
	 LIBPHDI_DISK_TYPE_EXPANDING );

	PHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libphdi_disk_descriptor_xml_file_get_disk_type(
	          NULL,
	          &disk_type,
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

	result = libphdi_disk_descriptor_xml_file_get_disk_type(
	          disk_descriptor_xml_file,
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
	result = libcdata_array_free(
	          &extent_values_array,
	          (int (*)(intptr_t **, libcerror_error_t **)) &libphdi_extent_values_free,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libphdi_disk_descriptor_xml_file_free(
	          &disk_descriptor_xml_file,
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
	if( extent_values_array != NULL )
	{
		libcdata_array_free(
		 &extent_values_array,
		 (int (*)(intptr_t **, libcerror_error_t **)) &libphdi_extent_values_free,
		 NULL );
	}
	if( disk_descriptor_xml_file != NULL )
	{
		libphdi_disk_descriptor_xml_file_free(
		 &disk_descriptor_xml_file,
		 NULL );
	}
	return( 0 );
}

/* Tests the libphdi_disk_descriptor_xml_file_get_storage_data function
 * Returns 1 if successful or 0 if not
 */
int phdi_test_disk_descriptor_xml_file_get_storage_data(
     void )
{
	libcdata_array_t *extent_values_array                        = NULL;
	libcerror_error_t *error                                     = NULL;
	libphdi_disk_descriptor_xml_file_t *disk_descriptor_xml_file = NULL;
	int disk_type                                                = 0;
	int number_of_extents                                        = 0;
	int result                                                   = 0;

	/* Initialize test
	 */
	result = libphdi_disk_descriptor_xml_file_initialize(
	          &disk_descriptor_xml_file,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_IS_NOT_NULL(
	 "disk_descriptor_xml_file",
	 disk_descriptor_xml_file );

	PHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = phdi_test_disk_descriptor_xml_file_read_string(
	          disk_descriptor_xml_file,
	          phdi_test_disk_descriptor_xml_data1,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libcdata_array_initialize(
	          &extent_values_array,
	          0,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_IS_NOT_NULL(
	 "extent_values_array",
	 extent_values_array );

	PHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases (Compressed)
	 */
	result = libphdi_disk_descriptor_xml_file_get_storage_data(
	          disk_descriptor_xml_file,
	          extent_values_array,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libcdata_array_get_number_of_entries(
	          extent_values_array,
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

	/* Test error cases
	 */
	result = libphdi_disk_descriptor_xml_file_get_storage_data(
	          NULL,
	          extent_values_array,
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

	result = libphdi_disk_descriptor_xml_file_get_storage_data(
	          disk_descriptor_xml_file,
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

	result = libphdi_disk_descriptor_xml_file_free(
	          &disk_descriptor_xml_file,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test regular cases (Plain)
	 */
	result = libphdi_disk_descriptor_xml_file_initialize(
	          &disk_descriptor_xml_file,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = phdi_test_disk_descriptor_xml_file_read_string(
	          disk_descriptor_xml_file,
	          phdi_test_disk_descriptor_xml_data_plain,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libphdi_disk_descriptor_xml_file_get_storage_data(
	          disk_descriptor_xml_file,
	          extent_values_array,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libphdi_disk_descriptor_xml_file_get_disk_type(
	          disk_descriptor_xml_file,
	          &disk_type,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "disk_type",
	 disk_type,
	 LIBPHDI_DISK_TYPE_FIXED );

	/* Clean up
	 */
	result = libcdata_array_free(
	          &extent_values_array,
	          (int (*)(intptr_t **, libcerror_error_t **)) &libphdi_extent_values_free,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libphdi_disk_descriptor_xml_file_free(
	          &disk_descriptor_xml_file,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_IS_NULL(
	 "disk_descriptor_xml_file",
	 disk_descriptor_xml_file );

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
	if( extent_values_array != NULL )
	{
		libcdata_array_free(
		 &extent_values_array,
		 (int (*)(intptr_t **, libcerror_error_t **)) &libphdi_extent_values_free,
		 NULL );
	}
	if( disk_descriptor_xml_file != NULL )
	{
		libphdi_disk_descriptor_xml_file_free(
		 &disk_descriptor_xml_file,
		 NULL );
	}
	return( 0 );
}

/* Tests the libphdi_disk_descriptor_xml_file_get_snapshots function
 * Returns 1 if successful or 0 if not
 */
int phdi_test_disk_descriptor_xml_file_get_snapshots(
     void )
{
	libcdata_array_t *snapshot_values_array                      = NULL;
	libcerror_error_t *error                                     = NULL;
	libphdi_disk_descriptor_xml_file_t *disk_descriptor_xml_file = NULL;
	int number_of_snapshots                                      = 0;
	int result                                                   = 0;

	/* Initialize test
	 */
	result = libphdi_disk_descriptor_xml_file_initialize(
	          &disk_descriptor_xml_file,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = phdi_test_disk_descriptor_xml_file_read_string(
	          disk_descriptor_xml_file,
	          phdi_test_disk_descriptor_xml_data1,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libcdata_array_initialize(
	          &snapshot_values_array,
	          0,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test regular cases
	 */
	result = libphdi_disk_descriptor_xml_file_get_snapshots(
	          disk_descriptor_xml_file,
	          snapshot_values_array,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libcdata_array_get_number_of_entries(
	          snapshot_values_array,
	          &number_of_snapshots,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "number_of_snapshots",
	 number_of_snapshots,
	 1 );

	/* Test error cases
	 */
	result = libphdi_disk_descriptor_xml_file_get_snapshots(
	          NULL,
	          snapshot_values_array,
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

	result = libphdi_disk_descriptor_xml_file_get_snapshots(
	          disk_descriptor_xml_file,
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
	result = libcdata_array_free(
	          &snapshot_values_array,
	          (int (*)(intptr_t **, libcerror_error_t **)) &libphdi_snapshot_values_free,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libphdi_disk_descriptor_xml_file_free(
	          &disk_descriptor_xml_file,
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
	if( snapshot_values_array != NULL )
	{
		libcdata_array_free(
		 &snapshot_values_array,
		 (int (*)(intptr_t **, libcerror_error_t **)) &libphdi_snapshot_values_free,
		 NULL );
	}
	if( disk_descriptor_xml_file != NULL )
	{
		libphdi_disk_descriptor_xml_file_free(
		 &disk_descriptor_xml_file,
		 NULL );
	}
	return( 0 );
}

/* Tests the libphdi_disk_descriptor_xml_file_set_root_tag function
 * Returns 1 if successful or 0 if not
 */
int phdi_test_disk_descriptor_xml_file_set_root_tag(
     void )
{
	libcerror_error_t *error                                     = NULL;
	libphdi_disk_descriptor_xml_file_t *disk_descriptor_xml_file = NULL;
	libphdi_xml_tag_t *tag                                       = NULL;
	int result                                                   = 0;

	/* Initialize test
	 */
	result = libphdi_disk_descriptor_xml_file_initialize(
	          &disk_descriptor_xml_file,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libphdi_xml_tag_initialize(
	          &tag,
	          (uint8_t *) "Parallels_disk_image",
	          20,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test regular cases
	 */
	result = libphdi_disk_descriptor_xml_file_set_root_tag(
	          disk_descriptor_xml_file,
	          tag,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	tag = NULL;

	/* Test error cases
	 */
	result = libphdi_disk_descriptor_xml_file_set_root_tag(
	          NULL,
	          disk_descriptor_xml_file->root_tag,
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

	result = libphdi_disk_descriptor_xml_file_set_root_tag(
	          disk_descriptor_xml_file,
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
	result = libphdi_disk_descriptor_xml_file_free(
	          &disk_descriptor_xml_file,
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
	if( tag != NULL )
	{
		libphdi_xml_tag_free(
		 &tag,
		 NULL );
	}
	if( disk_descriptor_xml_file != NULL )
	{
		libphdi_disk_descriptor_xml_file_free(
		 &disk_descriptor_xml_file,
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
	 "libphdi_disk_descriptor_xml_file_initialize",
	 phdi_test_disk_descriptor_xml_file_initialize );

	PHDI_TEST_RUN(
	 "libphdi_disk_descriptor_xml_file_free",
	 phdi_test_disk_descriptor_xml_file_free );

	PHDI_TEST_RUN(
	 "libphdi_disk_descriptor_xml_file_read_data",
	 phdi_test_disk_descriptor_xml_file_read_data );

	PHDI_TEST_RUN(
	 "libphdi_disk_descriptor_xml_file_read_file_io_handle",
	 phdi_test_disk_descriptor_xml_file_read_file_io_handle );

	PHDI_TEST_RUN(
	 "libphdi_disk_descriptor_xml_file_get_disk_parameters",
	 phdi_test_disk_descriptor_xml_file_get_disk_parameters );

	PHDI_TEST_RUN(
	 "libphdi_disk_descriptor_xml_file_get_disk_type",
	 phdi_test_disk_descriptor_xml_file_get_disk_type );

	PHDI_TEST_RUN(
	 "libphdi_disk_descriptor_xml_file_get_storage_data",
	 phdi_test_disk_descriptor_xml_file_get_storage_data );

	PHDI_TEST_RUN(
	 "libphdi_disk_descriptor_xml_file_get_snapshots",
	 phdi_test_disk_descriptor_xml_file_get_snapshots );

	PHDI_TEST_RUN(
	 "libphdi_disk_descriptor_xml_file_set_root_tag",
	 phdi_test_disk_descriptor_xml_file_set_root_tag );

#endif /* defined( __GNUC__ ) && !defined( LIBPHDI_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBPHDI_DLL_IMPORT )
on_error:
	return( EXIT_FAILURE );
#endif
}
