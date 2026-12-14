/*
 * OSS-Fuzz target for libphdi handle type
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

#define LIBPHDI_FUZZER_MAXIMUM_NUMBER_OF_IMAGES		16

/* Searches for a byte pattern inside a buffer
 * Returns the offset if found or data_size if not found
 */
static size_t handle_fuzzer_find_pattern(
               const uint8_t *data,
               size_t data_size,
               size_t start_offset,
               const uint8_t *pattern,
               size_t pattern_size )
{
	size_t data_offset    = 0;
	size_t pattern_offset = 0;

	if( ( pattern_size == 0 )
	 || ( data_size < pattern_size )
	 || ( start_offset > ( data_size - pattern_size ) ) )
	{
		return( data_size );
	}
	for( data_offset = start_offset;
	     data_offset <= ( data_size - pattern_size );
	     data_offset++ )
	{
		for( pattern_offset = 0;
		     pattern_offset < pattern_size;
		     pattern_offset++ )
		{
			if( data[ data_offset + pattern_offset ] != pattern[ pattern_offset ] )
			{
				break;
			}
		}
		if( pattern_offset == pattern_size )
		{
			return( data_offset );
		}
	}
	return( data_size );
}

/* Determines the XML descriptor prefix size in a combined fuzz input
 * Returns the XML size (or size if no trailing extent data is present)
 */
static size_t handle_fuzzer_find_xml_size(
               const uint8_t *data,
               size_t size )
{
	static const uint8_t closing_tag[ 23 ] = {
		'<', '/', 'P', 'a', 'r', 'a', 'l', 'l', 'e', 'l', 's', '_',
		'd', 'i', 's', 'k', '_', 'i', 'm', 'a', 'g', 'e', '>' };

	size_t xml_end_offset = 0;

	xml_end_offset = handle_fuzzer_find_pattern(
	                  data,
	                  size,
	                  0,
	                  closing_tag,
	                  23 );

	if( xml_end_offset >= size )
	{
		return( size );
	}
	xml_end_offset += 23;

	if( ( xml_end_offset < size )
	 && ( data[ xml_end_offset ] == '\r' ) )
	{
		xml_end_offset++;
	}
	if( ( xml_end_offset < size )
	 && ( data[ xml_end_offset ] == '\n' ) )
	{
		xml_end_offset++;
	}
	if( ( xml_end_offset < size )
	 && ( data[ xml_end_offset ] == 0 ) )
	{
		xml_end_offset++;
	}
	return( xml_end_offset );
}

/* Populates a file IO pool with memory-range handles sliced from extent_data
 * Returns 1 if successful or -1 on error
 */
static int handle_fuzzer_populate_file_io_pool(
            libbfio_pool_t *file_io_pool,
            const uint8_t *extent_data,
            size_t extent_data_size,
            int number_of_images )
{
	static const uint8_t sparse_signature[ 16 ] = {
		'W', 'i', 't', 'h', 'o', 'u', 't', 'F', 'r', 'e', 'e', 'S', 'p', 'a', 'c', 'e' };

	size_t slice_offsets[ LIBPHDI_FUZZER_MAXIMUM_NUMBER_OF_IMAGES + 1 ];

	libbfio_handle_t *extent_file_io_handle = NULL;
	size_t match_offset                     = 0;
	size_t search_offset                    = 0;
	size_t slice_offset                     = 0;
	size_t slice_size                       = 0;
	int entry_index                         = 0;
	int found_boundaries                    = 0;
	int image_index                         = 0;

	if( ( number_of_images <= 0 )
	 || ( number_of_images > LIBPHDI_FUZZER_MAXIMUM_NUMBER_OF_IMAGES ) )
	{
		return( -1 );
	}
	slice_offsets[ 0 ] = 0;

	if( number_of_images > 1 )
	{
		found_boundaries = 1;
		search_offset    = 16;

		while( found_boundaries < number_of_images )
		{
			match_offset = handle_fuzzer_find_pattern(
			                extent_data,
			                extent_data_size,
			                search_offset,
			                sparse_signature,
			                16 );

			if( match_offset >= extent_data_size )
			{
				break;
			}
			slice_offsets[ found_boundaries ] = match_offset;
			found_boundaries++;
			search_offset = match_offset + 16;
		}
		if( found_boundaries < number_of_images )
		{
			for( image_index = 1;
			     image_index < number_of_images;
			     image_index++ )
			{
				slice_offsets[ image_index ] = ( extent_data_size * (size_t) image_index ) / (size_t) number_of_images;
			}
		}
	}
	slice_offsets[ number_of_images ] = extent_data_size;

	for( image_index = 0;
	     image_index < number_of_images;
	     image_index++ )
	{
		slice_offset = slice_offsets[ image_index ];
		slice_size   = slice_offsets[ image_index + 1 ] - slice_offset;

		if( libbfio_memory_range_initialize(
		     &extent_file_io_handle,
		     NULL ) != 1 )
		{
			return( -1 );
		}
		if( libbfio_memory_range_set(
		     extent_file_io_handle,
		     (uint8_t *) &( extent_data[ slice_offset ] ),
		     slice_size,
		     NULL ) != 1 )
		{
			libbfio_handle_free(
			 &extent_file_io_handle,
			 NULL );

			return( -1 );
		}
		if( libbfio_pool_append_handle(
		     file_io_pool,
		     &entry_index,
		     extent_file_io_handle,
		     LIBBFIO_OPEN_READ,
		     NULL ) != 1 )
		{
			libbfio_handle_free(
			 &extent_file_io_handle,
			 NULL );

			return( -1 );
		}
		extent_file_io_handle = NULL;
	}
	return( 1 );
}

int LLVMFuzzerTestOneInput(
     const uint8_t *data,
     size_t size )
{
	uint8_t buffer[ 512 ];
	uint8_t utf8_string[ 128 ];
	uint16_t utf16_string[ 128 ];

	libbfio_handle_t *file_io_handle               = NULL;
	libbfio_pool_t *file_io_pool                   = NULL;
	libphdi_extent_descriptor_t *extent_descriptor = NULL;
	libphdi_handle_t *handle                       = NULL;
	const uint8_t *extent_data                     = NULL;
	off64_t current_offset                         = 0;
	off64_t media_offset                           = 0;
	size64_t media_size                            = 0;
	size_t extent_data_size                        = 0;
	size_t string_size                             = 0;
	size_t xml_size                                = 0;
	ssize_t read_count                             = 0;
	int codepage                                   = 0;
	int extent_index                               = 0;
	int extent_number_of_images                    = 0;
	int number_of_extents                          = 0;
	int number_of_snapshots                        = 0;
	int read_iterator                              = 0;
	int total_number_of_images                     = 0;

	(void) libphdi_get_version();
	(void) libphdi_get_access_flags_read();
	(void) libphdi_get_access_flags_read_write();
	(void) libphdi_get_access_flags_write();

	if( libphdi_get_codepage(
	     &codepage,
	     NULL ) == 1 )
	{
		libphdi_set_codepage(
		 codepage,
		 NULL );
	}
	xml_size = handle_fuzzer_find_xml_size(
	            data,
	            size );

	if( xml_size < size )
	{
		extent_data      = &( data[ xml_size ] );
		extent_data_size = size - xml_size;
	}
	else
	{
		extent_data      = data;
		extent_data_size = size;
	}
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
	libphdi_check_file_signature_file_io_handle(
	 file_io_handle,
	 NULL );

	if( libbfio_pool_initialize(
	     &file_io_pool,
	     0,
	     0,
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
	libphdi_handle_set_extent_data_files_path(
	 handle,
	 ".",
	 1,
	 NULL );

	libphdi_handle_set_maximum_number_of_open_handles(
	 handle,
	 8,
	 NULL );

	if( libphdi_handle_get_utf8_name_size(
	     handle,
	     &string_size,
	     NULL ) == 1 )
	{
		libphdi_handle_get_utf8_name(
		 handle,
		 utf8_string,
		 128,
		 NULL );
	}
	if( libphdi_handle_get_utf16_name_size(
	     handle,
	     &string_size,
	     NULL ) == 1 )
	{
		libphdi_handle_get_utf16_name(
		 handle,
		 utf16_string,
		 128,
		 NULL );
	}
	if( libphdi_handle_get_number_of_extents(
	     handle,
	     &number_of_extents,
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
	if( libphdi_handle_get_media_size(
	     handle,
	     &media_size,
	     NULL ) != 1 )
	{
		goto on_error_libphdi;
	}
	for( extent_index = 0;
	     extent_index < number_of_extents;
	     extent_index++ )
	{
		if( libphdi_handle_get_extent_descriptor_by_index(
		     handle,
		     extent_index,
		     &extent_descriptor,
		     NULL ) != 1 )
		{
			break;
		}
		if( libphdi_extent_descriptor_get_number_of_images(
		     extent_descriptor,
		     &extent_number_of_images,
		     NULL ) == 1 )
		{
			if( extent_number_of_images > ( LIBPHDI_FUZZER_MAXIMUM_NUMBER_OF_IMAGES - total_number_of_images ) )
			{
				total_number_of_images = LIBPHDI_FUZZER_MAXIMUM_NUMBER_OF_IMAGES + 1;
			}
			else
			{
				total_number_of_images += extent_number_of_images;
			}
		}
		libphdi_extent_descriptor_free(
		 &extent_descriptor,
		 NULL );

		if( total_number_of_images > LIBPHDI_FUZZER_MAXIMUM_NUMBER_OF_IMAGES )
		{
			break;
		}
	}
	if( ( total_number_of_images > 0 )
	 && ( total_number_of_images <= LIBPHDI_FUZZER_MAXIMUM_NUMBER_OF_IMAGES )
	 && ( handle_fuzzer_populate_file_io_pool(
	       file_io_pool,
	       extent_data,
	       extent_data_size,
	       total_number_of_images ) == 1 )
	 && ( libphdi_handle_open_extent_data_files_file_io_pool(
	       handle,
	       file_io_pool,
	       NULL ) == 1 ) )
	{
		libphdi_handle_set_maximum_number_of_open_handles(
		 handle,
		 8,
		 NULL );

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
			     0,
			     SEEK_SET,
			     NULL ) != -1 )
			{
				for( read_iterator = 0;
				     read_iterator < 8;
				     read_iterator++ )
				{
					read_count = libphdi_handle_read_buffer(
					              handle,
					              buffer,
					              512,
					              NULL );

					if( read_count <= 0 )
					{
						break;
					}
				}
			}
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
			if( libphdi_handle_seek_offset(
			     handle,
			     512,
			     SEEK_CUR,
			     NULL ) != -1 )
			{
				libphdi_handle_get_offset(
				 handle,
				 &current_offset,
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
			else if( libphdi_handle_seek_offset(
			          handle,
			          0,
			          SEEK_END,
			          NULL ) != -1 )
			{
				libphdi_handle_get_offset(
				 handle,
				 &current_offset,
				 NULL );
			}
		}
		libphdi_handle_signal_abort(
		 handle,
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
	/* Note that on error the handle still has a reference to file_io_pool
	 * that will be closed. Therefore the file IO pool and handle need to
	 * be freed after closing or freeing the handle.
	 */
	if( file_io_pool != NULL )
	{
		libbfio_pool_free(
		 &file_io_pool,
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

} /* extern "C" */
