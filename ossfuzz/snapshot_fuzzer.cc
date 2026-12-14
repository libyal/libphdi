/*
 * OSS-Fuzz target for libphdi snapshot type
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

/* Note that some of the OSS-Fuzz engines use C++
 */
extern "C" {

#include "ossfuzz_libbfio.h"
#include "ossfuzz_libphdi.h"

#if !defined( LIBPHDI_HAVE_BFIO )

/* Opens a handle using a Basic File IO (bfio) handle
 * Returns 1 if successful or -1 on error
 */
LIBPHDI_EXTERN \
int libphdi_handle_open_file_io_handle(
     libphdi_handle_t *handle,
     libbfio_handle_t *file_io_handle,
     int access_flags,
     libphdi_error_t **error );

#endif /* !defined( LIBPHDI_HAVE_BFIO ) */

/* Determines the XML descriptor prefix size in a combined fuzz input
 * Returns the XML size (or size if no trailing extent data is present)
 */
static size_t snapshot_fuzzer_find_xml_size(
               const uint8_t *data,
               size_t size )
{
	static const uint8_t closing_tag[ 23 ] = {
		'<', '/', 'P', 'a', 'r', 'a', 'l', 'l', 'e', 'l', 's', '_',
		'd', 'i', 's', 'k', '_', 'i', 'm', 'a', 'g', 'e', '>' };

	size_t data_offset = 0;
	size_t tag_offset  = 0;

	if( size < 23 )
	{
		return( size );
	}
	for( data_offset = 0;
	     data_offset <= ( size - 23 );
	     data_offset++ )
	{
		for( tag_offset = 0;
		     tag_offset < 23;
		     tag_offset++ )
		{
			if( data[ data_offset + tag_offset ] != closing_tag[ tag_offset ] )
			{
				break;
			}
		}
		if( tag_offset == 23 )
		{
			data_offset += 23;

			if( ( data_offset < size )
			 && ( data[ data_offset ] == '\r' ) )
			{
				data_offset++;
			}
			if( ( data_offset < size )
			 && ( data[ data_offset ] == '\n' ) )
			{
				data_offset++;
			}
			return( data_offset );
		}
	}
	return( size );
}

int LLVMFuzzerTestOneInput(
     const uint8_t *data,
     size_t size )
{
	uint8_t guid_data[ 16 ];

	libbfio_handle_t *file_io_handle = NULL;
	libphdi_handle_t *handle         = NULL;
	libphdi_snapshot_t *snapshot     = NULL;
	size_t xml_size                  = 0;
	int number_of_snapshots          = 0;
	int snapshot_index               = 0;

	xml_size = snapshot_fuzzer_find_xml_size(
	            data,
	            size );

	if( libbfio_memory_range_initialize(
	     &file_io_handle,
	     NULL ) != 1 )
	{
		return( 0 );
	}
	if( libbfio_memory_range_set(
	     file_io_handle,
	     (uint8_t *) data,
	     xml_size,
	     NULL ) != 1 )
	{
		goto on_error_libbfio;
	}
	if( libphdi_handle_initialize(
	     &handle,
	     NULL ) != 1 )
	{
		goto on_error_libbfio;
	}
	if( libphdi_handle_open_file_io_handle(
	     handle,
	     file_io_handle,
	     LIBPHDI_OPEN_READ,
	     NULL ) != 1 )
	{
		goto on_error_libphdi;
	}
	if( libphdi_handle_get_number_of_snapshots(
	     handle,
	     &number_of_snapshots,
	     NULL ) != 1 )
	{
		goto on_error_libphdi;
	}
	for( snapshot_index = 0;
	     snapshot_index < number_of_snapshots;
	     snapshot_index++ )
	{
		if( libphdi_handle_get_snapshot_by_index(
		     handle,
		     snapshot_index,
		     &snapshot,
		     NULL ) != 1 )
		{
			goto on_error_libphdi;
		}
		libphdi_snapshot_get_identifier(
		 snapshot,
		 guid_data,
		 16,
		 NULL );

		/* Note that the parent identifier is not available
		 * for a snapshot without a parent snapshot.
		 */
		libphdi_snapshot_get_parent_identifier(
		 snapshot,
		 guid_data,
		 16,
		 NULL );

		libphdi_snapshot_free(
		 &snapshot,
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
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	return( 0 );
}

} /* extern "C" */
