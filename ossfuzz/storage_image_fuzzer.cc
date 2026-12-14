/*
 * OSS-Fuzz target for libphdi sparse storage image parsing and reading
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

#include <stddef.h>
#include <stdint.h>
#include <stdio.h>

/* Note that some of the OSS-Fuzz engines use C++
 */
extern "C" {

#include <byte_stream.h>
#include <types.h>

#include "ossfuzz_libbfio.h"
#include "ossfuzz_libphdi.h"

#if !defined( LIBPHDI_HAVE_BFIO )

/* Determines if a file contains a PHDI file signature using a Basic File IO (bfio) handle
 * Returns 1 if true, 0 if not or -1 on error
 */
LIBPHDI_EXTERN \
int libphdi_check_file_signature_file_io_handle(
     libbfio_handle_t *file_io_handle,
     libphdi_error_t **error );

/* Opens a handle using a Basic File IO (bfio) handle
 * Returns 1 if successful or -1 on error
 */
LIBPHDI_EXTERN \
int libphdi_handle_open_file_io_handle(
     libphdi_handle_t *handle,
     libbfio_handle_t *file_io_handle,
     int access_flags,
     libphdi_error_t **error );

/* Opens the extent data files using a Basic File IO (bfio) pool
 * This function assumes the extent data files are in same order as defined by the descriptor file
 * Returns 1 if successful or -1 on error
 */
LIBPHDI_EXTERN \
int libphdi_handle_open_extent_data_files_file_io_pool(
     libphdi_handle_t *handle,
     libbfio_pool_t *file_io_pool,
     libphdi_error_t **error );

#endif /* !defined( LIBPHDI_HAVE_BFIO ) */

int LLVMFuzzerTestOneInput(
     const uint8_t *data,
     size_t size )
{
	char xml_buffer[ 1024 ];
	uint8_t buffer[ 512 ];

	libbfio_handle_t *extent_file_io_handle = NULL;
	libbfio_handle_t *xml_file_io_handle    = NULL;
	libbfio_pool_t *file_io_pool            = NULL;
	libphdi_handle_t *handle                = NULL;
	off64_t current_offset                  = 0;
	off64_t media_offset                    = 0;
	size64_t media_size                     = 0;
	uint64_t number_of_sectors              = 16;
	int entry_index                         = 0;
	int read_iterator                       = 0;
	int xml_length                          = 0;

	if( size >= 64 )
	{
		byte_stream_copy_to_uint64_little_endian(
		 &( data[ 36 ] ),
		 number_of_sectors );

		if( ( number_of_sectors == 0 )
		 || ( number_of_sectors > 1048576 ) )
		{
			number_of_sectors = 16;
		}
	}
	xml_length = snprintf(
	              xml_buffer,
	              sizeof( xml_buffer ),
	              "<?xml version='1.0' encoding='UTF-8'?>\n"
	              "<Parallels_disk_image Version=\"1.0\">\n"
	              "<Disk_Parameters>\n"
	              "<Disk_size>%" PRIu64 "</Disk_size>\n"
	              "</Disk_Parameters>\n"
	              "<StorageData>\n"
	              "<Storage>\n"
	              "<Start>0</Start>\n"
	              "<End>%" PRIu64 "</End>\n"
	              "<Blocksize>2048</Blocksize>\n"
	              "<Image>\n"
	              "<GUID>{5fbaabe3-6958-40ff-92a7-860e329aab41}</GUID>\n"
	              "<Type>Compressed</Type>\n"
	              "<File>image.hds</File>\n"
	              "</Image>\n"
	              "</Storage>\n"
	              "</StorageData>\n"
	              "<Snapshots>\n"
	              "<Shot>\n"
	              "<GUID>{5fbaabe3-6958-40ff-92a7-860e329aab41}</GUID>\n"
	              "<ParentGUID>{00000000-0000-0000-0000-000000000000}</ParentGUID>\n"
	              "</Shot>\n"
	              "</Snapshots>\n"
	              "</Parallels_disk_image>\n",
	              number_of_sectors,
	              number_of_sectors );

	if( ( xml_length <= 0 )
	 || ( (size_t) xml_length >= sizeof( xml_buffer ) ) )
	{
		return( 0 );
	}
	if( libbfio_memory_range_initialize(
	     &extent_file_io_handle,
	     NULL ) != 1 )
	{
		return( 0 );
	}
	if( libbfio_memory_range_set(
	     extent_file_io_handle,
	     (uint8_t *) data,
	     size,
	     NULL ) != 1 )
	{
		goto on_error_libbfio;
	}
	libphdi_check_file_signature_file_io_handle(
	 extent_file_io_handle,
	 NULL );

	if( libbfio_memory_range_initialize(
	     &xml_file_io_handle,
	     NULL ) != 1 )
	{
		goto on_error_libbfio;
	}
	if( libbfio_memory_range_set(
	     xml_file_io_handle,
	     (uint8_t *) xml_buffer,
	     (size_t) xml_length,
	     NULL ) != 1 )
	{
		goto on_error_libbfio;
	}
	if( libbfio_pool_initialize(
	     &file_io_pool,
	     0,
	     0,
	     NULL ) != 1 )
	{
		goto on_error_libbfio;
	}
	if( libbfio_pool_append_handle(
	     file_io_pool,
	     &entry_index,
	     extent_file_io_handle,
	     LIBBFIO_OPEN_READ,
	     NULL ) != 1 )
	{
		goto on_error_libbfio;
	}
	/* The file IO pool takes over management of the extent file IO handle
	 */
	extent_file_io_handle = NULL;

	if( libphdi_handle_initialize(
	     &handle,
	     NULL ) != 1 )
	{
		goto on_error_libbfio;
	}
	if( libphdi_handle_open_file_io_handle(
	     handle,
	     xml_file_io_handle,
	     LIBPHDI_OPEN_READ,
	     NULL ) != 1 )
	{
		goto on_error_libphdi;
	}
	if( libphdi_handle_open_extent_data_files_file_io_pool(
	     handle,
	     file_io_pool,
	     NULL ) != 1 )
	{
		goto on_error_libphdi;
	}
	if( libphdi_handle_get_media_size(
	     handle,
	     &media_size,
	     NULL ) != 1 )
	{
		goto on_error_libphdi;
	}
	for( read_iterator = 0;
	     read_iterator < 128;
	     read_iterator++ )
	{
		if( (size64_t) media_offset >= media_size )
		{
			break;
		}
		if( libphdi_handle_read_buffer_at_offset(
		     handle,
		     buffer,
		     497,
		     media_offset,
		     NULL ) == -1 )
		{
			break;
		}
		media_offset += 497;
	}
	if( media_size > 0 )
	{
		if( libphdi_handle_seek_offset(
		     handle,
		     (off64_t) ( media_size / 2 ),
		     SEEK_SET,
		     NULL ) != -1 )
		{
			libphdi_handle_read_buffer(
			 handle,
			 buffer,
			 512,
			 NULL );
		}
		if( media_size >= 512 )
		{
			if( libphdi_handle_seek_offset(
			     handle,
			     -512,
			     SEEK_END,
			     NULL ) != -1 )
			{
				libphdi_handle_read_buffer(
				 handle,
				 buffer,
				 512,
				 NULL );
			}
		}
		libphdi_handle_get_offset(
		 handle,
		 &current_offset,
		 NULL );
	}
	libphdi_handle_close(
	 handle,
	 NULL );

on_error_libphdi:
	libphdi_handle_free(
	 &handle,
	 NULL );

on_error_libbfio:
	if( file_io_pool != NULL )
	{
		libbfio_pool_free(
		 &file_io_pool,
		 NULL );
	}
	if( xml_file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &xml_file_io_handle,
		 NULL );
	}
	if( extent_file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &extent_file_io_handle,
		 NULL );
	}
	return( 0 );
}

} /* extern "C" */
