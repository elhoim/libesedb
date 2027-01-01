/*
 * Library file type testing program using a synthetic database image
 *
 * Copyright (C) 2009-2026, Joachim Metz <joachim.metz@gmail.com>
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

#include "esedb_test_database_image.h"
#include "esedb_test_functions.h"
#include "esedb_test_libbfio.h"
#include "esedb_test_libcdata.h"
#include "esedb_test_libcerror.h"
#include "esedb_test_libesedb.h"
#include "esedb_test_macros.h"
#include "esedb_test_memory.h"
#include "esedb_test_unused.h"

#if defined( __GNUC__ ) && !defined( LIBESEDB_DLL_IMPORT )
#include "../libesedb/libesedb_column.h"
#include "../libesedb/libesedb_data_definition.h"
#include "../libesedb/libesedb_file.h"
#include "../libesedb/libesedb_index.h"
#include "../libesedb/libesedb_long_value.h"
#include "../libesedb/libesedb_multi_value.h"
#include "../libesedb/libesedb_record.h"
#include "../libesedb/libesedb_table.h"
#endif

#if !defined( LIBESEDB_HAVE_BFIO )

LIBESEDB_EXTERN \
int libesedb_check_file_signature_file_io_handle(
     libbfio_handle_t *file_io_handle,
     libcerror_error_t **error );

LIBESEDB_EXTERN \
int libesedb_file_open_file_io_handle(
     libesedb_file_t *file,
     libbfio_handle_t *file_io_handle,
     int access_flags,
     libesedb_error_t **error );

#endif /* !defined( LIBESEDB_HAVE_BFIO ) */

#define ESEDB_TEST_FILE_IMAGE_MAXIMUM_PAGE_SIZE	16384

/* The page size and format revision of the database image variants
 */
uint32_t esedb_test_file_image_variants[ 4 ][ 2 ] = {
	{ 4096, 0x11 }, { 8192, 0x0c }, { 4096, 0x02 }, { 16384, 0x14 } };

uint8_t esedb_test_file_image_data[ ESEDB_TEST_FILE_IMAGE_MAXIMUM_PAGE_SIZE * ESEDB_TEST_DATABASE_IMAGE_NUMBER_OF_PAGES ];

/* Adds data to a digest of the values read
 */
void esedb_test_file_image_digest(
      uint64_t *digest,
      const void *data,
      size_t data_size )
{
	const uint8_t *byte_data = (const uint8_t *) data;

	while( data_size > 0 )
	{
		*digest = ( *digest ^ *byte_data ) * (uint64_t) 0x100000001b3ULL;

		byte_data += 1;
		data_size -= 1;
	}
}

/* A call that must not fail
 */
#define ESEDB_TEST_FILE_IMAGE_CHECK( expression ) \
	if( ( expression ) == -1 ) \
	{ \
		goto on_error; \
	}

/* Reads all the values of a long value
 * Returns 1 if successful or -1 on error
 */
int esedb_test_file_image_read_long_value(
     libesedb_long_value_t *long_value,
     uint32_t column_type,
     uint64_t *digest,
     libcerror_error_t **error )
{
	uint16_t utf16_string[ 64 ];
	uint8_t data[ 64 ];

	size64_t data_size     = 0;
	size64_t segment_size  = 0;
	size_t string_size     = 0;
	int number_of_segments = 0;
	int result             = 0;
	int segment_index      = 0;

	ESEDB_TEST_FILE_IMAGE_CHECK(
	 libesedb_long_value_get_data_size(
	  long_value,
	  &data_size,
	  error ) );

	esedb_test_file_image_digest(
	 digest,
	 &data_size,
	 sizeof( size64_t ) );

	if( data_size > sizeof( data ) )
	{
		goto on_error;
	}
	ESEDB_TEST_FILE_IMAGE_CHECK(
	 libesedb_long_value_get_data(
	  long_value,
	  data,
	  (size_t) data_size,
	  error ) );

	esedb_test_file_image_digest(
	 digest,
	 data,
	 (size_t) data_size );

	ESEDB_TEST_FILE_IMAGE_CHECK(
	 libesedb_long_value_get_number_of_data_segments(
	  long_value,
	  &number_of_segments,
	  error ) );

	for( segment_index = 0;
	     segment_index < number_of_segments;
	     segment_index++ )
	{
		ESEDB_TEST_FILE_IMAGE_CHECK(
		 libesedb_long_value_get_data_segment_size(
		  long_value,
		  segment_index,
		  &segment_size,
		  error ) );

		if( segment_size > sizeof( data ) )
		{
			goto on_error;
		}
		ESEDB_TEST_FILE_IMAGE_CHECK(
		 libesedb_long_value_get_data_segment(
		  long_value,
		  segment_index,
		  data,
		  (size_t) segment_size,
		  error ) );

		esedb_test_file_image_digest(
		 digest,
		 data,
		 (size_t) segment_size );
	}
	/* Only a long value of a text column can be read as a string
	 */
	if( column_type != LIBESEDB_COLUMN_TYPE_LARGE_TEXT )
	{
		return( 1 );
	}
	result = libesedb_long_value_get_utf8_string_size(
	          long_value,
	          &string_size,
	          error );

	ESEDB_TEST_FILE_IMAGE_CHECK(
	 result );

	if( result == 1 )
	{
		ESEDB_TEST_FILE_IMAGE_CHECK(
		 libesedb_long_value_get_utf8_string(
		  long_value,
		  data,
		  sizeof( data ),
		  error ) );

		esedb_test_file_image_digest(
		 digest,
		 data,
		 string_size );
	}
	result = libesedb_long_value_get_utf16_string_size(
	          long_value,
	          &string_size,
	          error );

	ESEDB_TEST_FILE_IMAGE_CHECK(
	 result );

	if( result == 1 )
	{
		ESEDB_TEST_FILE_IMAGE_CHECK(
		 libesedb_long_value_get_utf16_string(
		  long_value,
		  utf16_string,
		  64,
		  error ) );

		esedb_test_file_image_digest(
		 digest,
		 utf16_string,
		 string_size * 2 );
	}
	return( 1 );

on_error:
	return( -1 );
}

/* Reads all the values of a multi value
 * Returns 1 if successful or -1 on error
 */
int esedb_test_file_image_read_multi_value(
     libesedb_multi_value_t *multi_value,
     uint64_t *digest,
     libcerror_error_t **error )
{
	uint16_t utf16_string[ 64 ];
	uint8_t data[ 64 ];

	size_t data_size     = 0;
	uint32_t column_type = 0;
	int number_of_values = 0;
	int result           = 0;
	int value_index      = 0;

	ESEDB_TEST_FILE_IMAGE_CHECK(
	 libesedb_multi_value_get_column_type(
	  multi_value,
	  &column_type,
	  error ) );

	esedb_test_file_image_digest(
	 digest,
	 &column_type,
	 4 );

	ESEDB_TEST_FILE_IMAGE_CHECK(
	 libesedb_multi_value_get_number_of_values(
	  multi_value,
	  &number_of_values,
	  error ) );

	for( value_index = 0;
	     value_index < number_of_values;
	     value_index++ )
	{
		result = libesedb_multi_value_get_value_utf8_string_size(
		          multi_value,
		          value_index,
		          &data_size,
		          error );

		ESEDB_TEST_FILE_IMAGE_CHECK(
		 result );

		if( result == 1 )
		{
			ESEDB_TEST_FILE_IMAGE_CHECK(
			 libesedb_multi_value_get_value_utf8_string(
			  multi_value,
			  value_index,
			  data,
			  sizeof( data ),
			  error ) );

			esedb_test_file_image_digest(
			 digest,
			 data,
			 data_size );
		}
		result = libesedb_multi_value_get_value_utf16_string_size(
		          multi_value,
		          value_index,
		          &data_size,
		          error );

		ESEDB_TEST_FILE_IMAGE_CHECK(
		 result );

		if( result == 1 )
		{
			ESEDB_TEST_FILE_IMAGE_CHECK(
			 libesedb_multi_value_get_value_utf16_string(
			  multi_value,
			  value_index,
			  utf16_string,
			  64,
			  error ) );

			esedb_test_file_image_digest(
			 digest,
			 utf16_string,
			 data_size * 2 );
		}
	}
	return( 1 );

on_error:
	return( -1 );
}

/* Reads all the values of a record
 * Returns 1 if successful or -1 on error
 */
int esedb_test_file_image_read_record(
     libesedb_record_t *record,
     uint64_t *digest,
     libcerror_error_t **error )
{
	uint16_t utf16_string[ 64 ];
	uint8_t data[ 64 ];

	libesedb_long_value_t *long_value   = NULL;
	libesedb_multi_value_t *multi_value = NULL;
	double value_double                 = 0;
	float value_float                   = 0;
	size_t data_size                    = 0;
	uint64_t value_64bit                = 0;
	uint32_t column_identifier          = 0;
	uint32_t column_type                = 0;
	uint32_t value_32bit                = 0;
	uint16_t value_16bit                = 0;
	uint8_t value_8bit                  = 0;
	uint8_t value_data_flags            = 0;
	int is_long_value                   = 0;
	int is_multi_value                  = 0;
	int number_of_values                = 0;
	int result                          = 0;
	int value_entry                     = 0;

	ESEDB_TEST_FILE_IMAGE_CHECK(
	 libesedb_record_get_number_of_values(
	  record,
	  &number_of_values,
	  error ) );

	for( value_entry = 0;
	     value_entry < number_of_values;
	     value_entry++ )
	{
		ESEDB_TEST_FILE_IMAGE_CHECK(
		 libesedb_record_get_column_identifier(
		  record,
		  value_entry,
		  &column_identifier,
		  error ) );

		ESEDB_TEST_FILE_IMAGE_CHECK(
		 libesedb_record_get_column_type(
		  record,
		  value_entry,
		  &column_type,
		  error ) );

		ESEDB_TEST_FILE_IMAGE_CHECK(
		 libesedb_record_get_utf8_column_name_size(
		  record,
		  value_entry,
		  &data_size,
		  error ) );

		ESEDB_TEST_FILE_IMAGE_CHECK(
		 libesedb_record_get_utf8_column_name(
		  record,
		  value_entry,
		  data,
		  sizeof( data ),
		  error ) );

		esedb_test_file_image_digest(
		 digest,
		 data,
		 data_size );

		ESEDB_TEST_FILE_IMAGE_CHECK(
		 libesedb_record_get_utf16_column_name_size(
		  record,
		  value_entry,
		  &data_size,
		  error ) );

		ESEDB_TEST_FILE_IMAGE_CHECK(
		 libesedb_record_get_utf16_column_name(
		  record,
		  value_entry,
		  utf16_string,
		  64,
		  error ) );

		esedb_test_file_image_digest(
		 digest,
		 utf16_string,
		 data_size * 2 );

		result = libesedb_record_get_value_data_size(
		          record,
		          value_entry,
		          &data_size,
		          error );

		ESEDB_TEST_FILE_IMAGE_CHECK(
		 result );

		ESEDB_TEST_FILE_IMAGE_CHECK(
		 libesedb_record_get_value_data_flags(
		  record,
		  value_entry,
		  &value_data_flags,
		  error ) );

		esedb_test_file_image_digest(
		 digest,
		 &value_data_flags,
		 1 );

		if( ( result == 1 )
		 && ( data_size > 0 )
		 && ( data_size <= sizeof( data ) ) )
		{
			ESEDB_TEST_FILE_IMAGE_CHECK(
			 libesedb_record_get_value_data(
			  record,
			  value_entry,
			  data,
			  data_size,
			  error ) );

			esedb_test_file_image_digest(
			 digest,
			 data,
			 data_size );
		}
		is_long_value = libesedb_record_is_long_value(
		                 record,
		                 value_entry,
		                 error );

		ESEDB_TEST_FILE_IMAGE_CHECK(
		 is_long_value );

		is_multi_value = libesedb_record_is_multi_value(
		                  record,
		                  value_entry,
		                  error );

		ESEDB_TEST_FILE_IMAGE_CHECK(
		 is_multi_value );

		if( is_long_value == 1 )
		{
			result = libesedb_record_get_long_value(
			          record,
			          value_entry,
			          &long_value,
			          error );

			ESEDB_TEST_FILE_IMAGE_CHECK(
			 result );

			if( result == 1 )
			{
				ESEDB_TEST_FILE_IMAGE_CHECK(
				 esedb_test_file_image_read_long_value(
				  long_value,
				  column_type,
				  digest,
				  error ) );

				ESEDB_TEST_FILE_IMAGE_CHECK(
				 libesedb_long_value_free(
				  &long_value,
				  error ) );
			}
			continue;
		}
		if( is_multi_value == 1 )
		{
			result = libesedb_record_get_multi_value(
			          record,
			          value_entry,
			          &multi_value,
			          error );

			ESEDB_TEST_FILE_IMAGE_CHECK(
			 result );

			if( result == 1 )
			{
				ESEDB_TEST_FILE_IMAGE_CHECK(
				 esedb_test_file_image_read_multi_value(
				  multi_value,
				  digest,
				  error ) );

				ESEDB_TEST_FILE_IMAGE_CHECK(
				 libesedb_multi_value_free(
				  &multi_value,
				  error ) );
			}
			continue;
		}
		value_64bit  = 0;
		value_32bit  = 0;
		value_16bit  = 0;
		value_8bit   = 0;
		value_float  = 0;
		value_double = 0;

		switch( column_type )
		{
			case LIBESEDB_COLUMN_TYPE_BOOLEAN:
				ESEDB_TEST_FILE_IMAGE_CHECK(
				 libesedb_record_get_value_boolean(
				  record,
				  value_entry,
				  &value_8bit,
				  error ) );

				esedb_test_file_image_digest(
				 digest,
				 &value_8bit,
				 1 );
				break;

			case LIBESEDB_COLUMN_TYPE_INTEGER_8BIT_UNSIGNED:
				ESEDB_TEST_FILE_IMAGE_CHECK(
				 libesedb_record_get_value_8bit(
				  record,
				  value_entry,
				  &value_8bit,
				  error ) );

				esedb_test_file_image_digest(
				 digest,
				 &value_8bit,
				 1 );
				break;

			case LIBESEDB_COLUMN_TYPE_INTEGER_16BIT_SIGNED:
			case LIBESEDB_COLUMN_TYPE_INTEGER_16BIT_UNSIGNED:
				ESEDB_TEST_FILE_IMAGE_CHECK(
				 libesedb_record_get_value_16bit(
				  record,
				  value_entry,
				  &value_16bit,
				  error ) );

				esedb_test_file_image_digest(
				 digest,
				 &value_16bit,
				 2 );
				break;

			case LIBESEDB_COLUMN_TYPE_INTEGER_32BIT_SIGNED:
			case LIBESEDB_COLUMN_TYPE_INTEGER_32BIT_UNSIGNED:
				ESEDB_TEST_FILE_IMAGE_CHECK(
				 libesedb_record_get_value_32bit(
				  record,
				  value_entry,
				  &value_32bit,
				  error ) );

				esedb_test_file_image_digest(
				 digest,
				 &value_32bit,
				 4 );
				break;

			case LIBESEDB_COLUMN_TYPE_CURRENCY:
			case LIBESEDB_COLUMN_TYPE_INTEGER_64BIT_SIGNED:
				ESEDB_TEST_FILE_IMAGE_CHECK(
				 libesedb_record_get_value_64bit(
				  record,
				  value_entry,
				  &value_64bit,
				  error ) );

				esedb_test_file_image_digest(
				 digest,
				 &value_64bit,
				 8 );
				break;

			case LIBESEDB_COLUMN_TYPE_DATE_TIME:
				ESEDB_TEST_FILE_IMAGE_CHECK(
				 libesedb_record_get_value_filetime(
				  record,
				  value_entry,
				  &value_64bit,
				  error ) );

				esedb_test_file_image_digest(
				 digest,
				 &value_64bit,
				 8 );
				break;

			case LIBESEDB_COLUMN_TYPE_FLOAT_32BIT:
				ESEDB_TEST_FILE_IMAGE_CHECK(
				 libesedb_record_get_value_floating_point_32bit(
				  record,
				  value_entry,
				  &value_float,
				  error ) );

				esedb_test_file_image_digest(
				 digest,
				 &value_float,
				 sizeof( float ) );
				break;

			case LIBESEDB_COLUMN_TYPE_DOUBLE_64BIT:
				ESEDB_TEST_FILE_IMAGE_CHECK(
				 libesedb_record_get_value_floating_point_64bit(
				  record,
				  value_entry,
				  &value_double,
				  error ) );

				esedb_test_file_image_digest(
				 digest,
				 &value_double,
				 sizeof( double ) );
				break;

			case LIBESEDB_COLUMN_TYPE_TEXT:
			case LIBESEDB_COLUMN_TYPE_LARGE_TEXT:
				result = libesedb_record_get_value_utf8_string_size(
				          record,
				          value_entry,
				          &data_size,
				          error );

				ESEDB_TEST_FILE_IMAGE_CHECK(
				 result );

				if( result == 1 )
				{
					ESEDB_TEST_FILE_IMAGE_CHECK(
					 libesedb_record_get_value_utf8_string(
					  record,
					  value_entry,
					  data,
					  sizeof( data ),
					  error ) );

					esedb_test_file_image_digest(
					 digest,
					 data,
					 data_size );
				}
				result = libesedb_record_get_value_utf16_string_size(
				          record,
				          value_entry,
				          &data_size,
				          error );

				ESEDB_TEST_FILE_IMAGE_CHECK(
				 result );

				if( result == 1 )
				{
					ESEDB_TEST_FILE_IMAGE_CHECK(
					 libesedb_record_get_value_utf16_string(
					  record,
					  value_entry,
					  utf16_string,
					  64,
					  error ) );

					esedb_test_file_image_digest(
					 digest,
					 utf16_string,
					 data_size * 2 );
				}
				break;

			case LIBESEDB_COLUMN_TYPE_GUID:
				break;

			default:
				result = libesedb_record_get_value_binary_data_size(
				          record,
				          value_entry,
				          &data_size,
				          error );

				ESEDB_TEST_FILE_IMAGE_CHECK(
				 result );

				if( ( result == 1 )
				 && ( data_size > 0 )
				 && ( data_size <= sizeof( data ) ) )
				{
					ESEDB_TEST_FILE_IMAGE_CHECK(
					 libesedb_record_get_value_binary_data(
					  record,
					  value_entry,
					  data,
					  data_size,
					  error ) );

					esedb_test_file_image_digest(
					 digest,
					 data,
					 data_size );
				}
				break;
		}
	}
	return( 1 );

on_error:
	if( long_value != NULL )
	{
		libesedb_long_value_free(
		 &long_value,
		 NULL );
	}
	if( multi_value != NULL )
	{
		libesedb_multi_value_free(
		 &multi_value,
		 NULL );
	}
	return( -1 );
}

/* Reads all the columns, indexes and records of a table
 * Returns 1 if successful or -1 on error
 */
int esedb_test_file_image_read_table(
     libesedb_table_t *table,
     uint64_t *digest,
     libcerror_error_t **error )
{
	uint16_t utf16_string[ 64 ];
	uint8_t data[ 64 ];

	libesedb_column_t *column = NULL;
	libesedb_index_t *index   = NULL;
	libesedb_record_t *record = NULL;
	size_t data_size          = 0;
	uint32_t value_32bit      = 0;
	int entry                 = 0;
	int number_of_entries     = 0;
	int record_entry          = 0;
	int number_of_records     = 0;

	ESEDB_TEST_FILE_IMAGE_CHECK(
	 libesedb_table_get_identifier(
	  table,
	  &value_32bit,
	  error ) );

	esedb_test_file_image_digest(
	 digest,
	 &value_32bit,
	 4 );

	ESEDB_TEST_FILE_IMAGE_CHECK(
	 libesedb_table_get_utf8_name_size(
	  table,
	  &data_size,
	  error ) );

	ESEDB_TEST_FILE_IMAGE_CHECK(
	 libesedb_table_get_utf8_name(
	  table,
	  data,
	  sizeof( data ),
	  error ) );

	esedb_test_file_image_digest(
	 digest,
	 data,
	 data_size );

	ESEDB_TEST_FILE_IMAGE_CHECK(
	 libesedb_table_get_utf16_name_size(
	  table,
	  &data_size,
	  error ) );

	ESEDB_TEST_FILE_IMAGE_CHECK(
	 libesedb_table_get_utf16_name(
	  table,
	  utf16_string,
	  64,
	  error ) );

	esedb_test_file_image_digest(
	 digest,
	 utf16_string,
	 data_size * 2 );

	ESEDB_TEST_FILE_IMAGE_CHECK(
	 libesedb_table_get_utf8_template_name_size(
	  table,
	  &data_size,
	  error ) );

	if( data_size > 0 )
	{
		ESEDB_TEST_FILE_IMAGE_CHECK(
		 libesedb_table_get_utf8_template_name(
		  table,
		  data,
		  sizeof( data ),
		  error ) );

		esedb_test_file_image_digest(
		 digest,
		 data,
		 data_size );
	}
	ESEDB_TEST_FILE_IMAGE_CHECK(
	 libesedb_table_get_utf16_template_name_size(
	  table,
	  &data_size,
	  error ) );

	if( data_size > 0 )
	{
		ESEDB_TEST_FILE_IMAGE_CHECK(
		 libesedb_table_get_utf16_template_name(
		  table,
		  utf16_string,
		  64,
		  error ) );

		esedb_test_file_image_digest(
		 digest,
		 utf16_string,
		 data_size * 2 );
	}
	ESEDB_TEST_FILE_IMAGE_CHECK(
	 libesedb_table_get_number_of_columns(
	  table,
	  &number_of_entries,
	  0,
	  error ) );

	for( entry = 0;
	     entry < number_of_entries;
	     entry++ )
	{
		ESEDB_TEST_FILE_IMAGE_CHECK(
		 libesedb_table_get_column(
		  table,
		  entry,
		  &column,
		  0,
		  error ) );

		ESEDB_TEST_FILE_IMAGE_CHECK(
		 libesedb_column_get_identifier(
		  column,
		  &value_32bit,
		  error ) );

		esedb_test_file_image_digest(
		 digest,
		 &value_32bit,
		 4 );

		ESEDB_TEST_FILE_IMAGE_CHECK(
		 libesedb_column_get_type(
		  column,
		  &value_32bit,
		  error ) );

		esedb_test_file_image_digest(
		 digest,
		 &value_32bit,
		 4 );

		ESEDB_TEST_FILE_IMAGE_CHECK(
		 libesedb_column_get_utf8_name_size(
		  column,
		  &data_size,
		  error ) );

		ESEDB_TEST_FILE_IMAGE_CHECK(
		 libesedb_column_get_utf8_name(
		  column,
		  data,
		  sizeof( data ),
		  error ) );

		esedb_test_file_image_digest(
		 digest,
		 data,
		 data_size );

		ESEDB_TEST_FILE_IMAGE_CHECK(
		 libesedb_column_get_utf16_name_size(
		  column,
		  &data_size,
		  error ) );

		ESEDB_TEST_FILE_IMAGE_CHECK(
		 libesedb_column_get_utf16_name(
		  column,
		  utf16_string,
		  64,
		  error ) );

		esedb_test_file_image_digest(
		 digest,
		 utf16_string,
		 data_size * 2 );

		ESEDB_TEST_FILE_IMAGE_CHECK(
		 libesedb_column_free(
		  &column,
		  error ) );
	}
	ESEDB_TEST_FILE_IMAGE_CHECK(
	 libesedb_table_get_number_of_records(
	  table,
	  &number_of_records,
	  error ) );

	for( record_entry = 0;
	     record_entry < number_of_records;
	     record_entry++ )
	{
		ESEDB_TEST_FILE_IMAGE_CHECK(
		 libesedb_table_get_record(
		  table,
		  record_entry,
		  &record,
		  error ) );

		ESEDB_TEST_FILE_IMAGE_CHECK(
		 esedb_test_file_image_read_record(
		  record,
		  digest,
		  error ) );

		ESEDB_TEST_FILE_IMAGE_CHECK(
		 libesedb_record_free(
		  &record,
		  error ) );
	}
	ESEDB_TEST_FILE_IMAGE_CHECK(
	 libesedb_table_get_number_of_indexes(
	  table,
	  &number_of_entries,
	  error ) );

	for( entry = 0;
	     entry < number_of_entries;
	     entry++ )
	{
		ESEDB_TEST_FILE_IMAGE_CHECK(
		 libesedb_table_get_index(
		  table,
		  entry,
		  &index,
		  error ) );

		ESEDB_TEST_FILE_IMAGE_CHECK(
		 libesedb_index_get_identifier(
		  index,
		  &value_32bit,
		  error ) );

		esedb_test_file_image_digest(
		 digest,
		 &value_32bit,
		 4 );

		ESEDB_TEST_FILE_IMAGE_CHECK(
		 libesedb_index_get_utf8_name_size(
		  index,
		  &data_size,
		  error ) );

		ESEDB_TEST_FILE_IMAGE_CHECK(
		 libesedb_index_get_utf8_name(
		  index,
		  data,
		  sizeof( data ),
		  error ) );

		esedb_test_file_image_digest(
		 digest,
		 data,
		 data_size );

		ESEDB_TEST_FILE_IMAGE_CHECK(
		 libesedb_index_get_utf16_name_size(
		  index,
		  &data_size,
		  error ) );

		ESEDB_TEST_FILE_IMAGE_CHECK(
		 libesedb_index_get_utf16_name(
		  index,
		  utf16_string,
		  64,
		  error ) );

		esedb_test_file_image_digest(
		 digest,
		 utf16_string,
		 data_size * 2 );

		ESEDB_TEST_FILE_IMAGE_CHECK(
		 libesedb_index_get_number_of_records(
		  index,
		  &number_of_records,
		  error ) );

		for( record_entry = 0;
		     record_entry < number_of_records;
		     record_entry++ )
		{
			ESEDB_TEST_FILE_IMAGE_CHECK(
			 libesedb_index_get_record(
			  index,
			  record_entry,
			  &record,
			  error ) );

			ESEDB_TEST_FILE_IMAGE_CHECK(
			 esedb_test_file_image_read_record(
			  record,
			  digest,
			  error ) );

			ESEDB_TEST_FILE_IMAGE_CHECK(
			 libesedb_record_free(
			  &record,
			  error ) );
		}
		ESEDB_TEST_FILE_IMAGE_CHECK(
		 libesedb_index_free(
		  &index,
		  error ) );
	}
	return( 1 );

on_error:
	if( record != NULL )
	{
		libesedb_record_free(
		 &record,
		 NULL );
	}
	if( index != NULL )
	{
		libesedb_index_free(
		 &index,
		 NULL );
	}
	if( column != NULL )
	{
		libesedb_column_free(
		 &column,
		 NULL );
	}
	return( -1 );
}

/* Opens a file IO handle and reads everything it contains
 * Returns 1 if successful or -1 on error
 */
int esedb_test_file_image_read(
     libbfio_handle_t *file_io_handle,
     uint64_t *digest,
     libcerror_error_t **error )
{
	libesedb_file_t *file   = NULL;
	libesedb_table_t *table = NULL;
	uint32_t value_32bit[ 5 ];
	int number_of_tables = 0;
	int table_entry      = 0;

	*digest = (uint64_t) 0xcbf29ce484222325ULL;

	ESEDB_TEST_FILE_IMAGE_CHECK(
	 libesedb_file_initialize(
	  &file,
	  error ) );

	ESEDB_TEST_FILE_IMAGE_CHECK(
	 libesedb_file_open_file_io_handle(
	  file,
	  file_io_handle,
	  LIBESEDB_OPEN_READ,
	  error ) );

	ESEDB_TEST_FILE_IMAGE_CHECK(
	 libesedb_file_get_type(
	  file,
	  &( value_32bit[ 0 ] ),
	  error ) );

	ESEDB_TEST_FILE_IMAGE_CHECK(
	 libesedb_file_get_format_version(
	  file,
	  &( value_32bit[ 1 ] ),
	  &( value_32bit[ 2 ] ),
	  error ) );

	ESEDB_TEST_FILE_IMAGE_CHECK(
	 libesedb_file_get_database_state(
	  file,
	  &( value_32bit[ 3 ] ),
	  error ) );

	ESEDB_TEST_FILE_IMAGE_CHECK(
	 libesedb_file_get_page_size(
	  file,
	  &( value_32bit[ 4 ] ),
	  error ) );

	esedb_test_file_image_digest(
	 digest,
	 value_32bit,
	 sizeof( value_32bit ) );

	ESEDB_TEST_FILE_IMAGE_CHECK(
	 libesedb_file_get_creation_format_version(
	  file,
	  &( value_32bit[ 1 ] ),
	  &( value_32bit[ 2 ] ),
	  error ) );

	esedb_test_file_image_digest(
	 digest,
	 value_32bit,
	 sizeof( value_32bit ) );

	ESEDB_TEST_FILE_IMAGE_CHECK(
	 libesedb_file_get_number_of_tables(
	  file,
	  &number_of_tables,
	  error ) );

	esedb_test_file_image_digest(
	 digest,
	 &number_of_tables,
	 sizeof( int ) );

	for( table_entry = 0;
	     table_entry < number_of_tables;
	     table_entry++ )
	{
		ESEDB_TEST_FILE_IMAGE_CHECK(
		 libesedb_file_get_table(
		  file,
		  table_entry,
		  &table,
		  error ) );

		ESEDB_TEST_FILE_IMAGE_CHECK(
		 esedb_test_file_image_read_table(
		  table,
		  digest,
		  error ) );

		ESEDB_TEST_FILE_IMAGE_CHECK(
		 libesedb_table_free(
		  &table,
		  error ) );
	}
	ESEDB_TEST_FILE_IMAGE_CHECK(
	 libesedb_file_close(
	  file,
	  error ) );

	ESEDB_TEST_FILE_IMAGE_CHECK(
	 libesedb_file_free(
	  &file,
	  error ) );

	return( 1 );

on_error:
	if( table != NULL )
	{
		libesedb_table_free(
		 &table,
		 NULL );
	}
	if( file != NULL )
	{
		libesedb_file_free(
		 &file,
		 NULL );
	}
	return( -1 );
}

/* The IO handle of a file IO handle that can fail
 */
typedef struct esedb_test_file_image_io_handle esedb_test_file_image_io_handle_t;

struct esedb_test_file_image_io_handle
{
	/* The data
	 */
	const uint8_t *data;

	/* The data size
	 */
	size_t data_size;

	/* The current offset
	 */
	off64_t offset;

	/* The number of operations before one fails, where -1 represents never
	 */
	int operations_before_fail;

	/* Value to indicate the file IO handle is open
	 */
	int is_open;
};

/* Determines if the current operation should fail
 */
int esedb_test_file_image_io_handle_fail(
     esedb_test_file_image_io_handle_t *io_handle,
     libcerror_error_t **error )
{
	if( io_handle->operations_before_fail == 0 )
	{
		io_handle->operations_before_fail = -1;

		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_IO,
		 LIBCERROR_IO_ERROR_GENERIC,
		 "esedb_test_file_image_io_handle_fail: failing on request." );

		return( 1 );
	}
	else if( io_handle->operations_before_fail > 0 )
	{
		io_handle->operations_before_fail--;
	}
	return( 0 );
}

int esedb_test_file_image_io_handle_open(
     esedb_test_file_image_io_handle_t *io_handle,
     int access_flags ESEDB_TEST_ATTRIBUTE_UNUSED,
     libcerror_error_t **error )
{
	ESEDB_TEST_UNREFERENCED_PARAMETER( access_flags )

	if( esedb_test_file_image_io_handle_fail(
	     io_handle,
	     error ) != 0 )
	{
		return( -1 );
	}
	io_handle->is_open = 1;
	io_handle->offset  = 0;

	return( 1 );
}

int esedb_test_file_image_io_handle_close(
     esedb_test_file_image_io_handle_t *io_handle,
     libcerror_error_t **error )
{
	io_handle->is_open = 0;

	if( esedb_test_file_image_io_handle_fail(
	     io_handle,
	     error ) != 0 )
	{
		return( -1 );
	}
	return( 0 );
}

ssize_t esedb_test_file_image_io_handle_read(
         esedb_test_file_image_io_handle_t *io_handle,
         uint8_t *buffer,
         size_t size,
         libcerror_error_t **error )
{
	if( esedb_test_file_image_io_handle_fail(
	     io_handle,
	     error ) != 0 )
	{
		return( -1 );
	}
	if( (size_t) io_handle->offset >= io_handle->data_size )
	{
		return( 0 );
	}
	if( size > ( io_handle->data_size - (size_t) io_handle->offset ) )
	{
		size = io_handle->data_size - (size_t) io_handle->offset;
	}
	if( memory_copy(
	     buffer,
	     &( io_handle->data[ io_handle->offset ] ),
	     size ) == NULL )
	{
		return( -1 );
	}
	io_handle->offset += size;

	return( (ssize_t) size );
}

off64_t esedb_test_file_image_io_handle_seek_offset(
         esedb_test_file_image_io_handle_t *io_handle,
         off64_t offset,
         int whence,
         libcerror_error_t **error )
{
	if( esedb_test_file_image_io_handle_fail(
	     io_handle,
	     error ) != 0 )
	{
		return( -1 );
	}
	if( whence == SEEK_CUR )
	{
		offset += io_handle->offset;
	}
	else if( whence == SEEK_END )
	{
		offset += (off64_t) io_handle->data_size;
	}
	io_handle->offset = offset;

	return( offset );
}

int esedb_test_file_image_io_handle_exists(
     esedb_test_file_image_io_handle_t *io_handle,
     libcerror_error_t **error )
{
	if( esedb_test_file_image_io_handle_fail(
	     io_handle,
	     error ) != 0 )
	{
		return( -1 );
	}
	return( 1 );
}

int esedb_test_file_image_io_handle_is_open(
     esedb_test_file_image_io_handle_t *io_handle,
     libcerror_error_t **error )
{
	if( esedb_test_file_image_io_handle_fail(
	     io_handle,
	     error ) != 0 )
	{
		return( -1 );
	}
	return( io_handle->is_open );
}

int esedb_test_file_image_io_handle_get_size(
     esedb_test_file_image_io_handle_t *io_handle,
     size64_t *size,
     libcerror_error_t **error )
{
	if( esedb_test_file_image_io_handle_fail(
	     io_handle,
	     error ) != 0 )
	{
		return( -1 );
	}
	*size = (size64_t) io_handle->data_size;

	return( 1 );
}

/* Creates a file IO handle that uses the IO handle, which is not managed by it
 * Returns 1 if successful or -1 on error
 */
int esedb_test_file_image_initialize_file_io_handle(
     libbfio_handle_t **file_io_handle,
     esedb_test_file_image_io_handle_t *io_handle,
     libcerror_error_t **error )
{
	return( libbfio_handle_initialize(
	         file_io_handle,
	         (intptr_t *) io_handle,
	         NULL,
	         NULL,
	         (int (*)(intptr_t *, int, libcerror_error_t **)) esedb_test_file_image_io_handle_open,
	         (int (*)(intptr_t *, libcerror_error_t **)) esedb_test_file_image_io_handle_close,
	         (ssize_t (*)(intptr_t *, uint8_t *, size_t, libcerror_error_t **)) esedb_test_file_image_io_handle_read,
	         NULL,
	         (off64_t (*)(intptr_t *, off64_t, int, libcerror_error_t **)) esedb_test_file_image_io_handle_seek_offset,
	         (int (*)(intptr_t *, libcerror_error_t **)) esedb_test_file_image_io_handle_exists,
	         (int (*)(intptr_t *, libcerror_error_t **)) esedb_test_file_image_io_handle_is_open,
	         (int (*)(intptr_t *, size64_t *, libcerror_error_t **)) esedb_test_file_image_io_handle_get_size,
	         0,
	         error ) );
}

/* Reads the image data using a file IO handle that fails after a number of operations
 * Returns the result of reading, -2 if the file IO handle could not be created
 * or -3 if reading failed without an error
 */
int esedb_test_file_image_read_data(
     size_t data_size,
     int operations_before_fail,
     int *failure_triggered,
     uint64_t *digest )
{
	esedb_test_file_image_io_handle_t io_handle;

	libbfio_handle_t *file_io_handle = NULL;
	libcerror_error_t *error         = NULL;
	int result                       = 0;

	io_handle.data                   = esedb_test_file_image_data;
	io_handle.data_size              = data_size;
	io_handle.offset                 = 0;
	io_handle.operations_before_fail = -1;
	io_handle.is_open                = 0;

	if( esedb_test_file_image_initialize_file_io_handle(
	     &file_io_handle,
	     &io_handle,
	     &error ) != 1 )
	{
		libcerror_error_free(
		 &error );

		return( -2 );
	}
	io_handle.operations_before_fail = operations_before_fail;

	result = esedb_test_file_image_read(
	          file_io_handle,
	          digest,
	          &error );

	if( failure_triggered != NULL )
	{
		*failure_triggered = ( operations_before_fail >= 0 ) && ( io_handle.operations_before_fail == -1 );
	}
	io_handle.operations_before_fail = -1;

	/* A failure must be reported with an error
	 */
	if( ( result == -1 )
	 && ( error == NULL ) )
	{
		result = -3;
	}
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( libbfio_handle_free(
	     &file_io_handle,
	     NULL ) != 1 )
	{
		return( -2 );
	}
	return( result );
}

/* Tests reading the values of the database image variants
 * Returns 1 if successful or 0 if not
 */
int esedb_test_file_image_values(
     int variant )
{
	static const uint8_t guid[ 16 ] = { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15 };

	uint8_t data[ 64 ];

	libbfio_handle_t *file_io_handle    = NULL;
	libcerror_error_t *error            = NULL;
	libesedb_column_t *column           = NULL;
	libesedb_file_t *file               = NULL;
	libesedb_index_t *index             = NULL;
	libesedb_long_value_t *long_value   = NULL;
	libesedb_multi_value_t *multi_value = NULL;
	libesedb_record_t *record           = NULL;
	libesedb_table_t *table             = NULL;
	double value_double                 = 0;
	float value_float                   = 0;
	size64_t long_value_data_size       = 0;
	size_t data_size                    = 0;
	uint64_t value_64bit                = 0;
	uint32_t format_revision            = 0;
	uint32_t page_size                  = 0;
	uint32_t value_32bit                = 0;
	uint16_t value_16bit                = 0;
	uint8_t value_8bit                  = 0;
	int number_of_entries               = 0;
	int record_entry                    = 0;
	int result                          = 0;

	page_size       = esedb_test_file_image_variants[ variant ][ 0 ];
	format_revision = esedb_test_file_image_variants[ variant ][ 1 ];

	result = esedb_test_database_image_build(
	          esedb_test_file_image_data,
	          sizeof( esedb_test_file_image_data ),
	          page_size,
	          format_revision );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = esedb_test_open_file_io_handle(
	          &file_io_handle,
	          esedb_test_file_image_data,
	          (size_t) page_size * ESEDB_TEST_DATABASE_IMAGE_NUMBER_OF_PAGES,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libesedb_check_file_signature_file_io_handle(
	          file_io_handle,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libesedb_file_initialize(
	          &file,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libesedb_file_open_file_io_handle(
	          file,
	          file_io_handle,
	          LIBESEDB_OPEN_READ,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );
	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libesedb_file_get_page_size(
	          file,
	          &value_32bit,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );
	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "page_size",
	 (int) value_32bit,
	 (int) page_size );

	result = libesedb_file_get_number_of_tables(
	          file,
	          &number_of_entries,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );
	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "number_of_tables",
	 number_of_entries,
	 3 );

	result = libesedb_file_get_table_by_utf8_name(
	          file,
	          (const uint8_t *) "Missing",
	          7,
	          &table,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );
	ESEDB_TEST_ASSERT_IS_NULL(
	 "table",
	 table );

	result = libesedb_file_get_table_by_utf8_name(
	          file,
	          (const uint8_t *) "Main",
	          4,
	          &table,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );
	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "table",
	 table );

	result = libesedb_table_get_identifier(
	          table,
	          &value_32bit,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );
	ESEDB_TEST_ASSERT_EQUAL_UINT32(
	 "identifier",
	 value_32bit,
	 10 );

	result = libesedb_table_get_utf8_template_name_size(
	          table,
	          &data_size,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );
	ESEDB_TEST_ASSERT_EQUAL_SIZE(
	 "data_size",
	 data_size,
	 (size_t) 0 );

	result = libesedb_table_get_number_of_columns(
	          table,
	          &number_of_entries,
	          0,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );
	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "number_of_columns",
	 number_of_entries,
	 20 );

	result = libesedb_table_get_column(
	          table,
	          19,
	          &column,
	          0,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libesedb_column_get_identifier(
	          column,
	          &value_32bit,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );
	ESEDB_TEST_ASSERT_EQUAL_UINT32(
	 "identifier",
	 value_32bit,
	 260 );

	result = libesedb_column_get_type(
	          column,
	          &value_32bit,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );
	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "type",
	 (int) value_32bit,
	 LIBESEDB_COLUMN_TYPE_LARGE_TEXT );

	result = libesedb_column_get_utf8_name(
	          column,
	          data,
	          64,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = memory_compare(
	          data,
	          "LongText",
	          9 );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libesedb_column_free(
	          &column,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libesedb_table_get_number_of_records(
	          table,
	          &number_of_entries,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );
	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "number_of_records",
	 number_of_entries,
	 3 );

	/* Record 1 contains a value for every column
	 */
	result = libesedb_table_get_record(
	          table,
	          0,
	          &record,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );
	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libesedb_record_get_value_32bit(
	          record,
	          0,
	          &value_32bit,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );
	ESEDB_TEST_ASSERT_EQUAL_UINT32(
	 "value_32bit",
	 value_32bit,
	 1 );

	result = libesedb_record_get_value_boolean(
	          record,
	          1,
	          &value_8bit,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );
	ESEDB_TEST_ASSERT_EQUAL_UINT8(
	 "value_boolean",
	 value_8bit,
	 1 );

	result = libesedb_record_get_value_8bit(
	          record,
	          2,
	          &value_8bit,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );
	ESEDB_TEST_ASSERT_EQUAL_UINT8(
	 "value_8bit",
	 value_8bit,
	 0x7f );

	result = libesedb_record_get_value_16bit(
	          record,
	          3,
	          &value_16bit,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );
	ESEDB_TEST_ASSERT_EQUAL_UINT16(
	 "value_16bit",
	 value_16bit,
	 0x1234 );

	result = libesedb_record_get_value_16bit(
	          record,
	          4,
	          &value_16bit,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );
	ESEDB_TEST_ASSERT_EQUAL_UINT16(
	 "value_16bit",
	 value_16bit,
	 0x5678 );

	result = libesedb_record_get_value_32bit(
	          record,
	          5,
	          &value_32bit,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );
	ESEDB_TEST_ASSERT_EQUAL_UINT32(
	 "value_32bit",
	 value_32bit,
	 (uint32_t) 0x55667788UL );

	result = libesedb_record_get_value_64bit(
	          record,
	          6,
	          &value_64bit,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );
	ESEDB_TEST_ASSERT_EQUAL_UINT64(
	 "value_64bit",
	 value_64bit,
	 (uint64_t) 0x0102030405060708ULL );

	result = libesedb_record_get_value_64bit(
	          record,
	          7,
	          &value_64bit,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );
	ESEDB_TEST_ASSERT_EQUAL_UINT64(
	 "value_64bit",
	 value_64bit,
	 (uint64_t) 0x1122334455667788ULL );

	result = libesedb_record_get_value_filetime(
	          record,
	          8,
	          &value_64bit,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );
	ESEDB_TEST_ASSERT_EQUAL_UINT64(
	 "value_filetime",
	 value_64bit,
	 (uint64_t) 0x01d0000000000000ULL );

	result = libesedb_record_get_value_floating_point_32bit(
	          record,
	          9,
	          &value_float,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libesedb_record_get_value_floating_point_64bit(
	          record,
	          10,
	          &value_double,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );
	ESEDB_TEST_ASSERT_EQUAL_FLOAT(
	 "value_double",
	 value_double,
	 2.5 );

	result = libesedb_record_get_value_data(
	          record,
	          11,
	          data,
	          16,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = memory_compare(
	          data,
	          guid,
	          16 );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libesedb_record_get_value_utf8_string(
	          record,
	          12,
	          data,
	          64,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = memory_compare(
	          data,
	          "Hello",
	          6 );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libesedb_record_get_value_utf8_string(
	          record,
	          13,
	          data,
	          64,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = memory_compare(
	          data,
	          "Hi",
	          3 );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libesedb_record_get_value_binary_data_size(
	          record,
	          14,
	          &data_size,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );
	ESEDB_TEST_ASSERT_EQUAL_SIZE(
	 "data_size",
	 data_size,
	 (size_t) 4 );

	result = libesedb_record_get_value_binary_data(
	          record,
	          14,
	          data,
	          4,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );
	ESEDB_TEST_ASSERT_EQUAL_UINT8(
	 "data",
	 data[ 0 ],
	 0xde );
	ESEDB_TEST_ASSERT_EQUAL_UINT8(
	 "data",
	 data[ 3 ],
	 0xef );

	result = libesedb_record_get_value_utf8_string(
	          record,
	          15,
	          data,
	          64,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = memory_compare(
	          data,
	          "Tag",
	          4 );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Only the first tagged value is checked in the linear tagged data types format
	 */
	if( format_revision > 2 )
	{
		result = libesedb_record_is_long_value(
		          record,
		          16,
		          &error );

		ESEDB_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libesedb_record_get_long_value(
		          record,
		          16,
		          &long_value,
		          &error );

		ESEDB_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );
		ESEDB_TEST_ASSERT_IS_NOT_NULL(
		 "long_value",
		 long_value );

		result = libesedb_long_value_get_data_size(
		          long_value,
		          &long_value_data_size,
		          &error );

		ESEDB_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );
		ESEDB_TEST_ASSERT_EQUAL_UINT64(
		 "data_size",
		 (uint64_t) long_value_data_size,
		 (uint64_t) 36 );

		result = libesedb_long_value_get_data(
		          long_value,
		          data,
		          36,
		          &error );

		ESEDB_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = memory_compare(
		          data,
		          "abcdefghijklmnopqrstuvwxyz0123456789",
		          36 );

		ESEDB_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );

		result = libesedb_long_value_free(
		          &long_value,
		          &error );

		ESEDB_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libesedb_record_is_multi_value(
		          record,
		          17,
		          &error );

		ESEDB_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libesedb_record_is_multi_value(
		          record,
		          16,
		          &error );

		ESEDB_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );

		result = libesedb_record_is_long_value(
		          record,
		          17,
		          &error );

		ESEDB_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );

		result = libesedb_record_get_multi_value(
		          record,
		          17,
		          &multi_value,
		          &error );

		ESEDB_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );
		ESEDB_TEST_ASSERT_IS_NOT_NULL(
		 "multi_value",
		 multi_value );

		result = libesedb_multi_value_get_number_of_values(
		          multi_value,
		          &number_of_entries,
		          &error );

		ESEDB_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );
		ESEDB_TEST_ASSERT_EQUAL_INT(
		 "number_of_values",
		 number_of_entries,
		 2 );

		result = libesedb_multi_value_get_value_utf8_string(
		          multi_value,
		          1,
		          data,
		          64,
		          &error );

		ESEDB_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = memory_compare(
		          data,
		          "Yo",
		          3 );

		ESEDB_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );

		result = libesedb_multi_value_free(
		          &multi_value,
		          &error );

		ESEDB_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libesedb_record_get_value_utf8_string(
		          record,
		          18,
		          data,
		          64,
		          &error );

		ESEDB_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = memory_compare(
		          data,
		          "seven bits",
		          11 );

		ESEDB_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );

		result = libesedb_record_get_long_value(
		          record,
		          19,
		          &long_value,
		          &error );

		ESEDB_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libesedb_long_value_get_number_of_data_segments(
		          long_value,
		          &number_of_entries,
		          &error );

		ESEDB_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );
		ESEDB_TEST_ASSERT_EQUAL_INT(
		 "number_of_data_segments",
		 number_of_entries,
		 2 );

		result = libesedb_long_value_get_utf8_string(
		          long_value,
		          data,
		          64,
		          &error );

		ESEDB_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = memory_compare(
		          data,
		          "Hello world",
		          12 );

		ESEDB_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );

		result = libesedb_long_value_free(
		          &long_value,
		          &error );

		ESEDB_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );
	}
	result = libesedb_record_free(
	          &record,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Record 2 only contains the identifier
	 */
	result = libesedb_table_get_record(
	          table,
	          1,
	          &record,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libesedb_record_get_value_32bit(
	          record,
	          0,
	          &value_32bit,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );
	ESEDB_TEST_ASSERT_EQUAL_UINT32(
	 "value_32bit",
	 value_32bit,
	 2 );

	result = libesedb_record_get_value_utf8_string_size(
	          record,
	          12,
	          &data_size,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libesedb_record_free(
	          &record,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* The index returns the records in reverse order
	 */
	result = libesedb_table_get_index(
	          table,
	          0,
	          &index,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libesedb_index_get_identifier(
	          index,
	          &value_32bit,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );
	ESEDB_TEST_ASSERT_EQUAL_UINT32(
	 "identifier",
	 value_32bit,
	 12 );

	result = libesedb_index_get_number_of_records(
	          index,
	          &number_of_entries,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );
	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "number_of_records",
	 number_of_entries,
	 3 );

	for( record_entry = 0;
	     record_entry < 3;
	     record_entry++ )
	{
		result = libesedb_index_get_record(
		          index,
		          record_entry,
		          &record,
		          &error );

		ESEDB_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libesedb_record_get_value_32bit(
		          record,
		          0,
		          &value_32bit,
		          &error );

		ESEDB_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );
		ESEDB_TEST_ASSERT_EQUAL_UINT32(
		 "value_32bit",
		 value_32bit,
		 (uint32_t) ( 3 - record_entry ) );

		result = libesedb_record_free(
		          &record,
		          &error );

		ESEDB_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );
	}
	result = libesedb_index_free(
	          &index,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libesedb_table_free(
	          &table,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* The table "Derived" has the columns of table "Template" followed by its own
	 */
	result = libesedb_file_get_table_by_utf8_name(
	          file,
	          (const uint8_t *) "Derived",
	          7,
	          &table,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libesedb_table_get_utf8_template_name(
	          table,
	          data,
	          64,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = memory_compare(
	          data,
	          "Template",
	          9 );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libesedb_table_get_number_of_columns(
	          table,
	          &number_of_entries,
	          0,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );
	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "number_of_columns",
	 number_of_entries,
	 3 );

	result = libesedb_table_get_number_of_columns(
	          table,
	          &number_of_entries,
	          LIBESEDB_GET_COLUMN_FLAG_IGNORE_TEMPLATE_TABLE,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );
	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "number_of_columns",
	 number_of_entries,
	 1 );

	result = libesedb_table_get_column(
	          table,
	          1,
	          &column,
	          0,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libesedb_column_get_identifier(
	          column,
	          &value_32bit,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );
	ESEDB_TEST_ASSERT_EQUAL_UINT32(
	 "identifier",
	 value_32bit,
	 128 );

	result = libesedb_column_free(
	          &column,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libesedb_table_get_record(
	          table,
	          0,
	          &record,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libesedb_record_get_value_utf8_string(
	          record,
	          1,
	          data,
	          64,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = memory_compare(
	          data,
	          "Base",
	          5 );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libesedb_record_get_value_utf8_string(
	          record,
	          2,
	          data,
	          64,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = memory_compare(
	          data,
	          "Derived",
	          8 );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libesedb_record_free(
	          &record,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libesedb_table_free(
	          &table,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libesedb_file_signal_abort(
	          file,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libesedb_file_free(
	          &file,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = esedb_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );
	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( multi_value != NULL )
	{
		libesedb_multi_value_free(
		 &multi_value,
		 NULL );
	}
	if( long_value != NULL )
	{
		libesedb_long_value_free(
		 &long_value,
		 NULL );
	}
	if( record != NULL )
	{
		libesedb_record_free(
		 &record,
		 NULL );
	}
	if( index != NULL )
	{
		libesedb_index_free(
		 &index,
		 NULL );
	}
	if( column != NULL )
	{
		libesedb_column_free(
		 &column,
		 NULL );
	}
	if( table != NULL )
	{
		libesedb_table_free(
		 &table,
		 NULL );
	}
	if( file != NULL )
	{
		libesedb_file_free(
		 &file,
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

/* The objects that refer to table "Main" and its first record
 */
typedef struct esedb_test_file_image_objects esedb_test_file_image_objects_t;

struct esedb_test_file_image_objects
{
	/* The file IO handle
	 */
	libbfio_handle_t *file_io_handle;

	/* The file
	 */
	libesedb_file_t *file;

	/* The table
	 */
	libesedb_table_t *table;

	/* The first column of the table
	 */
	libesedb_column_t *column;

	/* The first index of the table
	 */
	libesedb_index_t *index;

	/* The first record of the table
	 */
	libesedb_record_t *record;

	/* The long value of column "LongText"
	 */
	libesedb_long_value_t *long_value;

	/* The multi value of column "MultiText"
	 */
	libesedb_multi_value_t *multi_value;
};

/* Frees the objects
 * Returns 1 if successful or -1 on error
 */
int esedb_test_file_image_objects_free(
     esedb_test_file_image_objects_t *objects,
     libcerror_error_t **error )
{
	int result = 1;

	if( objects->multi_value != NULL )
	{
		if( libesedb_multi_value_free(
		     &( objects->multi_value ),
		     error ) != 1 )
		{
			result = -1;
		}
	}
	if( objects->long_value != NULL )
	{
		if( libesedb_long_value_free(
		     &( objects->long_value ),
		     error ) != 1 )
		{
			result = -1;
		}
	}
	if( objects->record != NULL )
	{
		if( libesedb_record_free(
		     &( objects->record ),
		     error ) != 1 )
		{
			result = -1;
		}
	}
	if( objects->index != NULL )
	{
		if( libesedb_index_free(
		     &( objects->index ),
		     error ) != 1 )
		{
			result = -1;
		}
	}
	if( objects->column != NULL )
	{
		if( libesedb_column_free(
		     &( objects->column ),
		     error ) != 1 )
		{
			result = -1;
		}
	}
	if( objects->table != NULL )
	{
		if( libesedb_table_free(
		     &( objects->table ),
		     error ) != 1 )
		{
			result = -1;
		}
	}
	if( objects->file != NULL )
	{
		if( libesedb_file_free(
		     &( objects->file ),
		     error ) != 1 )
		{
			result = -1;
		}
	}
	if( objects->file_io_handle != NULL )
	{
		if( libbfio_handle_free(
		     &( objects->file_io_handle ),
		     error ) != 1 )
		{
			result = -1;
		}
	}
	return( result );
}

/* Builds the database image and opens the objects
 * Returns 1 if successful or -1 on error
 */
int esedb_test_file_image_objects_open(
     esedb_test_file_image_objects_t *objects,
     libcerror_error_t **error )
{
	objects->file_io_handle = NULL;
	objects->file           = NULL;
	objects->table          = NULL;
	objects->column         = NULL;
	objects->index          = NULL;
	objects->record         = NULL;
	objects->long_value     = NULL;
	objects->multi_value    = NULL;

	if( ( esedb_test_database_image_build(
	       esedb_test_file_image_data,
	       sizeof( esedb_test_file_image_data ),
	       4096,
	       0x11 ) != 1 )
	 || ( esedb_test_open_file_io_handle(
	       &( objects->file_io_handle ),
	       esedb_test_file_image_data,
	       4096 * ESEDB_TEST_DATABASE_IMAGE_NUMBER_OF_PAGES,
	       error ) != 1 )
	 || ( libesedb_file_initialize(
	       &( objects->file ),
	       error ) != 1 )
	 || ( libesedb_file_open_file_io_handle(
	       objects->file,
	       objects->file_io_handle,
	       LIBESEDB_OPEN_READ,
	       error ) != 1 )
	 || ( libesedb_file_get_table(
	       objects->file,
	       0,
	       &( objects->table ),
	       error ) != 1 )
	 || ( libesedb_table_get_column(
	       objects->table,
	       0,
	       &( objects->column ),
	       0,
	       error ) != 1 )
	 || ( libesedb_table_get_index(
	       objects->table,
	       0,
	       &( objects->index ),
	       error ) != 1 )
	 || ( libesedb_table_get_record(
	       objects->table,
	       0,
	       &( objects->record ),
	       error ) != 1 )
	 || ( libesedb_record_get_long_value(
	       objects->record,
	       19,
	       &( objects->long_value ),
	       error ) != 1 )
	 || ( libesedb_record_get_multi_value(
	       objects->record,
	       17,
	       &( objects->multi_value ),
	       error ) != 1 ) )
	{
		esedb_test_file_image_objects_free(
		 objects,
		 NULL );

		return( -1 );
	}
	return( 1 );
}

/* A call that must fail with an error
 */
#define ESEDB_TEST_FILE_IMAGE_ASSERT_ERROR( expression ) \
	result = expression; \
	ESEDB_TEST_ASSERT_EQUAL_INT( "result", result, -1 ); \
	ESEDB_TEST_ASSERT_IS_NOT_NULL( "error", error ); \
	libcerror_error_free( &error )

/* Tests the error cases of the public functions with opened objects
 * Returns 1 if successful or 0 if not
 */
int esedb_test_file_image_error_cases(
     void )
{
	esedb_test_file_image_objects_t objects;

	uint16_t utf16_name[ 4 ] = { 'M', 'a', 'i', 'n' };

	libcerror_error_t *error  = NULL;
	libesedb_column_t *column = NULL;
	libesedb_index_t *index   = NULL;
	libesedb_record_t *record = NULL;
	libesedb_table_t *table   = NULL;
	uint32_t value_32bit      = 7;
	int number_of_entries     = 7;
	int result                = 0;

	result = esedb_test_file_image_objects_open(
	          &objects,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* File functions
	 */
	ESEDB_TEST_FILE_IMAGE_ASSERT_ERROR(
	 libesedb_file_get_type(
	  NULL,
	  &value_32bit,
	  &error ) );

	ESEDB_TEST_FILE_IMAGE_ASSERT_ERROR(
	 libesedb_file_get_type(
	  objects.file,
	  NULL,
	  &error ) );

	ESEDB_TEST_FILE_IMAGE_ASSERT_ERROR(
	 libesedb_file_get_page_size(
	  NULL,
	  &value_32bit,
	  &error ) );

	ESEDB_TEST_FILE_IMAGE_ASSERT_ERROR(
	 libesedb_file_get_page_size(
	  objects.file,
	  NULL,
	  &error ) );

	ESEDB_TEST_FILE_IMAGE_ASSERT_ERROR(
	 libesedb_file_get_database_state(
	  NULL,
	  &value_32bit,
	  &error ) );

	ESEDB_TEST_FILE_IMAGE_ASSERT_ERROR(
	 libesedb_file_get_database_state(
	  objects.file,
	  NULL,
	  &error ) );

	ESEDB_TEST_FILE_IMAGE_ASSERT_ERROR(
	 libesedb_file_get_number_of_tables(
	  NULL,
	  &number_of_entries,
	  &error ) );

	ESEDB_TEST_FILE_IMAGE_ASSERT_ERROR(
	 libesedb_file_get_number_of_tables(
	  objects.file,
	  NULL,
	  &error ) );

	ESEDB_TEST_FILE_IMAGE_ASSERT_ERROR(
	 libesedb_file_get_format_version(
	  NULL,
	  &value_32bit,
	  &value_32bit,
	  &error ) );

	ESEDB_TEST_FILE_IMAGE_ASSERT_ERROR(
	 libesedb_file_get_format_version(
	  objects.file,
	  NULL,
	  &value_32bit,
	  &error ) );

	ESEDB_TEST_FILE_IMAGE_ASSERT_ERROR(
	 libesedb_file_get_format_version(
	  objects.file,
	  &value_32bit,
	  NULL,
	  &error ) );

	ESEDB_TEST_FILE_IMAGE_ASSERT_ERROR(
	 libesedb_file_get_creation_format_version(
	  NULL,
	  &value_32bit,
	  &value_32bit,
	  &error ) );

	ESEDB_TEST_FILE_IMAGE_ASSERT_ERROR(
	 libesedb_file_get_creation_format_version(
	  objects.file,
	  NULL,
	  &value_32bit,
	  &error ) );

	ESEDB_TEST_FILE_IMAGE_ASSERT_ERROR(
	 libesedb_file_get_creation_format_version(
	  objects.file,
	  &value_32bit,
	  NULL,
	  &error ) );

	ESEDB_TEST_FILE_IMAGE_ASSERT_ERROR(
	 libesedb_file_signal_abort(
	  NULL,
	  &error ) );

	ESEDB_TEST_FILE_IMAGE_ASSERT_ERROR(
	 libesedb_file_close(
	  NULL,
	  &error ) );

	ESEDB_TEST_FILE_IMAGE_ASSERT_ERROR(
	 libesedb_file_open_file_io_handle(
	  objects.file,
	  objects.file_io_handle,
	  LIBESEDB_OPEN_READ,
	  &error ) );

	ESEDB_TEST_FILE_IMAGE_ASSERT_ERROR(
	 libesedb_file_get_table(
	  NULL,
	  0,
	  &table,
	  &error ) );

	ESEDB_TEST_FILE_IMAGE_ASSERT_ERROR(
	 libesedb_file_get_table(
	  objects.file,
	  0,
	  NULL,
	  &error ) );

	ESEDB_TEST_FILE_IMAGE_ASSERT_ERROR(
	 libesedb_file_get_table(
	  objects.file,
	  0,
	  &( objects.table ),
	  &error ) );

	ESEDB_TEST_FILE_IMAGE_ASSERT_ERROR(
	 libesedb_file_get_table(
	  objects.file,
	  -1,
	  &table,
	  &error ) );

	ESEDB_TEST_FILE_IMAGE_ASSERT_ERROR(
	 libesedb_file_get_table(
	  objects.file,
	  3,
	  &table,
	  &error ) );

	ESEDB_TEST_FILE_IMAGE_ASSERT_ERROR(
	 libesedb_file_get_table_by_utf8_name(
	  NULL,
	  (const uint8_t *) "Main",
	  4,
	  &table,
	  &error ) );

	ESEDB_TEST_FILE_IMAGE_ASSERT_ERROR(
	 libesedb_file_get_table_by_utf8_name(
	  objects.file,
	  NULL,
	  4,
	  &table,
	  &error ) );

	ESEDB_TEST_FILE_IMAGE_ASSERT_ERROR(
	 libesedb_file_get_table_by_utf8_name(
	  objects.file,
	  (const uint8_t *) "Main",
	  (size_t) SSIZE_MAX + 1,
	  &table,
	  &error ) );

	ESEDB_TEST_FILE_IMAGE_ASSERT_ERROR(
	 libesedb_file_get_table_by_utf8_name(
	  objects.file,
	  (const uint8_t *) "Main",
	  4,
	  NULL,
	  &error ) );

	ESEDB_TEST_FILE_IMAGE_ASSERT_ERROR(
	 libesedb_file_get_table_by_utf8_name(
	  objects.file,
	  (const uint8_t *) "Main",
	  4,
	  &( objects.table ),
	  &error ) );

	ESEDB_TEST_FILE_IMAGE_ASSERT_ERROR(
	 libesedb_file_get_table_by_utf16_name(
	  NULL,
	  utf16_name,
	  4,
	  &table,
	  &error ) );

	ESEDB_TEST_FILE_IMAGE_ASSERT_ERROR(
	 libesedb_file_get_table_by_utf16_name(
	  objects.file,
	  NULL,
	  4,
	  &table,
	  &error ) );

	ESEDB_TEST_FILE_IMAGE_ASSERT_ERROR(
	 libesedb_file_get_table_by_utf16_name(
	  objects.file,
	  utf16_name,
	  (size_t) SSIZE_MAX + 1,
	  &table,
	  &error ) );

	ESEDB_TEST_FILE_IMAGE_ASSERT_ERROR(
	 libesedb_file_get_table_by_utf16_name(
	  objects.file,
	  utf16_name,
	  4,
	  NULL,
	  &error ) );

	ESEDB_TEST_FILE_IMAGE_ASSERT_ERROR(
	 libesedb_file_get_table_by_utf16_name(
	  objects.file,
	  utf16_name,
	  4,
	  &( objects.table ),
	  &error ) );

	/* Table functions
	 */
	ESEDB_TEST_FILE_IMAGE_ASSERT_ERROR(
	 libesedb_table_get_utf8_template_name_size(
	  objects.table,
	  NULL,
	  &error ) );

	ESEDB_TEST_FILE_IMAGE_ASSERT_ERROR(
	 libesedb_table_get_utf16_template_name_size(
	  objects.table,
	  NULL,
	  &error ) );

	ESEDB_TEST_FILE_IMAGE_ASSERT_ERROR(
	 libesedb_table_get_column(
	  objects.table,
	  -1,
	  &column,
	  0,
	  &error ) );

	ESEDB_TEST_FILE_IMAGE_ASSERT_ERROR(
	 libesedb_table_get_column(
	  objects.table,
	  20,
	  &column,
	  0,
	  &error ) );

	ESEDB_TEST_FILE_IMAGE_ASSERT_ERROR(
	 libesedb_table_get_index(
	  objects.table,
	  2,
	  &index,
	  &error ) );

	ESEDB_TEST_FILE_IMAGE_ASSERT_ERROR(
	 libesedb_table_get_record(
	  objects.table,
	  3,
	  &record,
	  &error ) );

	/* Record functions
	 */
	ESEDB_TEST_FILE_IMAGE_ASSERT_ERROR(
	 libesedb_record_get_value_data_flags(
	  objects.record,
	  0,
	  NULL,
	  &error ) );

	ESEDB_TEST_FILE_IMAGE_ASSERT_ERROR(
	 libesedb_record_get_long_value(
	  objects.record,
	  19,
	  &( objects.long_value ),
	  &error ) );

	ESEDB_TEST_FILE_IMAGE_ASSERT_ERROR(
	 libesedb_record_get_multi_value(
	  objects.record,
	  17,
	  &( objects.multi_value ),
	  &error ) );

	/* The values passed to the failing calls must not have been changed
	 */
	ESEDB_TEST_ASSERT_IS_NULL(
	 "column",
	 column );
	ESEDB_TEST_ASSERT_IS_NULL(
	 "index",
	 index );
	ESEDB_TEST_ASSERT_IS_NULL(
	 "record",
	 record );
	ESEDB_TEST_ASSERT_IS_NULL(
	 "table",
	 table );
	ESEDB_TEST_ASSERT_EQUAL_UINT32(
	 "value_32bit",
	 value_32bit,
	 (uint32_t) 7 );
	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "number_of_entries",
	 number_of_entries,
	 7 );

	result = esedb_test_file_image_objects_free(
	          &objects,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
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
	esedb_test_file_image_objects_free(
	 &objects,
	 NULL );

	return( 0 );
}

#if defined( __GNUC__ ) && !defined( LIBESEDB_DLL_IMPORT )

/* Removes a pointer from an object, so that the object can no longer be read
 */
void esedb_test_file_image_remove_pointer(
      void *pointer_reference,
      intptr_t **saved_pointer )
{
	intptr_t *replacement = NULL;

	(void) memory_copy(
	        saved_pointer,
	        pointer_reference,
	        sizeof( intptr_t * ) );

	(void) memory_copy(
	        pointer_reference,
	        &replacement,
	        sizeof( intptr_t * ) );
}

/* Restores a pointer that was removed from an object
 */
void esedb_test_file_image_restore_pointer(
      void *pointer_reference,
      intptr_t **saved_pointer )
{
	(void) memory_copy(
	        pointer_reference,
	        saved_pointer,
	        sizeof( intptr_t * ) );
}

/* Tests that the values of a record cannot be retrieved
 * Returns 1 if successful or 0 if not
 */
int esedb_test_file_image_unreadable_record_values(
     libesedb_record_t *record )
{
	uint16_t utf16_string[ 64 ];
	uint8_t data[ 64 ];

	libcerror_error_t *error            = NULL;
	libesedb_long_value_t *long_value   = NULL;
	libesedb_multi_value_t *multi_value = NULL;
	double value_double                 = 7.0;
	float value_float                   = 7.0;
	size_t data_size                    = 7;
	uint64_t value_64bit                = 7;
	uint32_t value_32bit                = 7;
	uint16_t value_16bit                = 7;
	uint8_t value_8bit                  = 7;
	int result                          = 0;

	ESEDB_TEST_FILE_IMAGE_ASSERT_ERROR(
	 libesedb_record_get_value_boolean(
	  record,
	  1,
	  &value_8bit,
	  &error ) );

	ESEDB_TEST_FILE_IMAGE_ASSERT_ERROR(
	 libesedb_record_get_value_8bit(
	  record,
	  2,
	  &value_8bit,
	  &error ) );

	ESEDB_TEST_FILE_IMAGE_ASSERT_ERROR(
	 libesedb_record_get_value_16bit(
	  record,
	  3,
	  &value_16bit,
	  &error ) );

	ESEDB_TEST_FILE_IMAGE_ASSERT_ERROR(
	 libesedb_record_get_value_32bit(
	  record,
	  0,
	  &value_32bit,
	  &error ) );

	ESEDB_TEST_FILE_IMAGE_ASSERT_ERROR(
	 libesedb_record_get_value_64bit(
	  record,
	  6,
	  &value_64bit,
	  &error ) );

	ESEDB_TEST_FILE_IMAGE_ASSERT_ERROR(
	 libesedb_record_get_value_filetime(
	  record,
	  8,
	  &value_64bit,
	  &error ) );

	ESEDB_TEST_FILE_IMAGE_ASSERT_ERROR(
	 libesedb_record_get_value_floating_point_32bit(
	  record,
	  9,
	  &value_float,
	  &error ) );

	ESEDB_TEST_FILE_IMAGE_ASSERT_ERROR(
	 libesedb_record_get_value_floating_point_64bit(
	  record,
	  10,
	  &value_double,
	  &error ) );

	ESEDB_TEST_FILE_IMAGE_ASSERT_ERROR(
	 libesedb_record_get_value_utf8_string_size(
	  record,
	  12,
	  &data_size,
	  &error ) );

	ESEDB_TEST_FILE_IMAGE_ASSERT_ERROR(
	 libesedb_record_get_value_utf8_string(
	  record,
	  12,
	  data,
	  64,
	  &error ) );

	ESEDB_TEST_FILE_IMAGE_ASSERT_ERROR(
	 libesedb_record_get_value_utf16_string_size(
	  record,
	  12,
	  &data_size,
	  &error ) );

	ESEDB_TEST_FILE_IMAGE_ASSERT_ERROR(
	 libesedb_record_get_value_utf16_string(
	  record,
	  12,
	  utf16_string,
	  64,
	  &error ) );

	ESEDB_TEST_FILE_IMAGE_ASSERT_ERROR(
	 libesedb_record_get_value_binary_data_size(
	  record,
	  14,
	  &data_size,
	  &error ) );

	ESEDB_TEST_FILE_IMAGE_ASSERT_ERROR(
	 libesedb_record_get_value_binary_data(
	  record,
	  14,
	  data,
	  64,
	  &error ) );

	ESEDB_TEST_FILE_IMAGE_ASSERT_ERROR(
	 libesedb_record_get_long_value(
	  record,
	  19,
	  &long_value,
	  &error ) );

	ESEDB_TEST_FILE_IMAGE_ASSERT_ERROR(
	 libesedb_record_get_multi_value(
	  record,
	  17,
	  &multi_value,
	  &error ) );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "long_value",
	 long_value );
	ESEDB_TEST_ASSERT_IS_NULL(
	 "multi_value",
	 multi_value );
	ESEDB_TEST_ASSERT_EQUAL_SIZE(
	 "data_size",
	 data_size,
	 (size_t) 7 );
	ESEDB_TEST_ASSERT_EQUAL_FLOAT(
	 "value_double",
	 value_double,
	 7.0 );
	ESEDB_TEST_ASSERT_EQUAL_FLOAT(
	 "value_float",
	 (double) value_float,
	 7.0 );
	ESEDB_TEST_ASSERT_EQUAL_UINT64(
	 "value_64bit",
	 value_64bit,
	 (uint64_t) 7 );
	ESEDB_TEST_ASSERT_EQUAL_UINT32(
	 "value_32bit",
	 value_32bit,
	 (uint32_t) 7 );
	ESEDB_TEST_ASSERT_EQUAL_UINT16(
	 "value_16bit",
	 value_16bit,
	 7 );
	ESEDB_TEST_ASSERT_EQUAL_UINT8(
	 "value_8bit",
	 value_8bit,
	 7 );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests that the data of the values of a record cannot be retrieved
 * Returns 1 if successful or 0 if not
 */
int esedb_test_file_image_unreadable_record_data(
     libesedb_record_t *record )
{
	uint8_t data[ 64 ];

	libcerror_error_t *error = NULL;
	size_t data_size         = 7;
	uint8_t value_data_flags = 7;
	int result               = 0;

	ESEDB_TEST_FILE_IMAGE_ASSERT_ERROR(
	 libesedb_record_get_value_data_size(
	  record,
	  0,
	  &data_size,
	  &error ) );

	ESEDB_TEST_FILE_IMAGE_ASSERT_ERROR(
	 libesedb_record_get_value_data(
	  record,
	  0,
	  data,
	  64,
	  &error ) );

	ESEDB_TEST_FILE_IMAGE_ASSERT_ERROR(
	 libesedb_record_get_value_data_flags(
	  record,
	  0,
	  &value_data_flags,
	  &error ) );

	ESEDB_TEST_FILE_IMAGE_ASSERT_ERROR(
	 libesedb_record_is_long_value(
	  record,
	  16,
	  &error ) );

	ESEDB_TEST_FILE_IMAGE_ASSERT_ERROR(
	 libesedb_record_is_multi_value(
	  record,
	  17,
	  &error ) );

	ESEDB_TEST_ASSERT_EQUAL_SIZE(
	 "data_size",
	 data_size,
	 (size_t) 7 );
	ESEDB_TEST_ASSERT_EQUAL_UINT8(
	 "value_data_flags",
	 value_data_flags,
	 7 );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests that the column names of a record cannot be retrieved
 * Returns 1 if successful or 0 if not
 */
int esedb_test_file_image_unreadable_record_column_names(
     libesedb_record_t *record )
{
	uint16_t utf16_string[ 64 ];
	uint8_t data[ 64 ];

	libcerror_error_t *error = NULL;
	size_t data_size         = 7;
	int result               = 0;

	ESEDB_TEST_FILE_IMAGE_ASSERT_ERROR(
	 libesedb_record_get_utf8_column_name_size(
	  record,
	  0,
	  &data_size,
	  &error ) );

	ESEDB_TEST_FILE_IMAGE_ASSERT_ERROR(
	 libesedb_record_get_utf8_column_name(
	  record,
	  0,
	  data,
	  64,
	  &error ) );

	ESEDB_TEST_FILE_IMAGE_ASSERT_ERROR(
	 libesedb_record_get_utf16_column_name_size(
	  record,
	  0,
	  &data_size,
	  &error ) );

	ESEDB_TEST_FILE_IMAGE_ASSERT_ERROR(
	 libesedb_record_get_utf16_column_name(
	  record,
	  0,
	  utf16_string,
	  64,
	  &error ) );

	ESEDB_TEST_ASSERT_EQUAL_SIZE(
	 "data_size",
	 data_size,
	 (size_t) 7 );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests that the names of a table cannot be retrieved
 * Returns 1 if successful or 0 if not
 */
int esedb_test_file_image_unreadable_table_names(
     libesedb_table_t *table )
{
	uint16_t utf16_string[ 64 ];
	uint8_t data[ 64 ];

	libcerror_error_t *error = NULL;
	size_t data_size         = 7;
	int result               = 0;

	ESEDB_TEST_FILE_IMAGE_ASSERT_ERROR(
	 libesedb_table_get_utf8_name_size(
	  table,
	  &data_size,
	  &error ) );

	ESEDB_TEST_FILE_IMAGE_ASSERT_ERROR(
	 libesedb_table_get_utf8_name(
	  table,
	  data,
	  64,
	  &error ) );

	ESEDB_TEST_FILE_IMAGE_ASSERT_ERROR(
	 libesedb_table_get_utf16_name_size(
	  table,
	  &data_size,
	  &error ) );

	ESEDB_TEST_FILE_IMAGE_ASSERT_ERROR(
	 libesedb_table_get_utf16_name(
	  table,
	  utf16_string,
	  64,
	  &error ) );

	ESEDB_TEST_FILE_IMAGE_ASSERT_ERROR(
	 libesedb_table_get_utf8_template_name_size(
	  table,
	  &data_size,
	  &error ) );

	ESEDB_TEST_FILE_IMAGE_ASSERT_ERROR(
	 libesedb_table_get_utf8_template_name(
	  table,
	  data,
	  64,
	  &error ) );

	ESEDB_TEST_FILE_IMAGE_ASSERT_ERROR(
	 libesedb_table_get_utf16_template_name_size(
	  table,
	  &data_size,
	  &error ) );

	ESEDB_TEST_FILE_IMAGE_ASSERT_ERROR(
	 libesedb_table_get_utf16_template_name(
	  table,
	  utf16_string,
	  64,
	  &error ) );

	ESEDB_TEST_ASSERT_EQUAL_SIZE(
	 "data_size",
	 data_size,
	 (size_t) 7 );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests that the names of a column cannot be retrieved
 * Returns 1 if successful or 0 if not
 */
int esedb_test_file_image_unreadable_column_names(
     libesedb_column_t *column )
{
	uint16_t utf16_string[ 64 ];
	uint8_t data[ 64 ];

	libcerror_error_t *error = NULL;
	size_t data_size         = 7;
	int result               = 0;

	ESEDB_TEST_FILE_IMAGE_ASSERT_ERROR(
	 libesedb_column_get_utf8_name_size(
	  column,
	  &data_size,
	  &error ) );

	ESEDB_TEST_FILE_IMAGE_ASSERT_ERROR(
	 libesedb_column_get_utf8_name(
	  column,
	  data,
	  64,
	  &error ) );

	ESEDB_TEST_FILE_IMAGE_ASSERT_ERROR(
	 libesedb_column_get_utf16_name_size(
	  column,
	  &data_size,
	  &error ) );

	ESEDB_TEST_FILE_IMAGE_ASSERT_ERROR(
	 libesedb_column_get_utf16_name(
	  column,
	  utf16_string,
	  64,
	  &error ) );

	ESEDB_TEST_ASSERT_EQUAL_SIZE(
	 "data_size",
	 data_size,
	 (size_t) 7 );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests that the names of an index cannot be retrieved
 * Returns 1 if successful or 0 if not
 */
int esedb_test_file_image_unreadable_index_names(
     libesedb_index_t *index )
{
	uint16_t utf16_string[ 64 ];
	uint8_t data[ 64 ];

	libcerror_error_t *error = NULL;
	size_t data_size         = 7;
	int result               = 0;

	ESEDB_TEST_FILE_IMAGE_ASSERT_ERROR(
	 libesedb_index_get_utf8_name_size(
	  index,
	  &data_size,
	  &error ) );

	ESEDB_TEST_FILE_IMAGE_ASSERT_ERROR(
	 libesedb_index_get_utf8_name(
	  index,
	  data,
	  64,
	  &error ) );

	ESEDB_TEST_FILE_IMAGE_ASSERT_ERROR(
	 libesedb_index_get_utf16_name_size(
	  index,
	  &data_size,
	  &error ) );

	ESEDB_TEST_FILE_IMAGE_ASSERT_ERROR(
	 libesedb_index_get_utf16_name(
	  index,
	  utf16_string,
	  64,
	  &error ) );

	ESEDB_TEST_ASSERT_EQUAL_SIZE(
	 "data_size",
	 data_size,
	 (size_t) 7 );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests that the data of a long value cannot be retrieved
 * Returns 1 if successful or 0 if not
 */
int esedb_test_file_image_unreadable_long_value(
     libesedb_long_value_t *long_value )
{
	uint16_t utf16_string[ 64 ];
	uint8_t data[ 64 ];

	libcerror_error_t *error      = NULL;
	size64_t long_value_data_size = 7;
	size_t data_size              = 7;
	int result                    = 0;

	ESEDB_TEST_FILE_IMAGE_ASSERT_ERROR(
	 libesedb_long_value_get_utf8_string_size(
	  long_value,
	  &data_size,
	  &error ) );

	ESEDB_TEST_FILE_IMAGE_ASSERT_ERROR(
	 libesedb_long_value_get_utf8_string(
	  long_value,
	  data,
	  64,
	  &error ) );

	ESEDB_TEST_FILE_IMAGE_ASSERT_ERROR(
	 libesedb_long_value_get_utf16_string_size(
	  long_value,
	  &data_size,
	  &error ) );

	ESEDB_TEST_FILE_IMAGE_ASSERT_ERROR(
	 libesedb_long_value_get_utf16_string(
	  long_value,
	  utf16_string,
	  64,
	  &error ) );

	ESEDB_TEST_FILE_IMAGE_ASSERT_ERROR(
	 libesedb_long_value_get_data_size(
	  long_value,
	  &long_value_data_size,
	  &error ) );

	ESEDB_TEST_FILE_IMAGE_ASSERT_ERROR(
	 libesedb_long_value_get_data(
	  long_value,
	  data,
	  64,
	  &error ) );

	ESEDB_TEST_ASSERT_EQUAL_SIZE(
	 "data_size",
	 data_size,
	 (size_t) 7 );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests that the values of a multi value cannot be retrieved
 * Returns 1 if successful or 0 if not
 */
int esedb_test_file_image_unreadable_multi_value(
     libesedb_multi_value_t *multi_value )
{
	uint16_t utf16_string[ 64 ];
	uint8_t data[ 64 ];

	libcerror_error_t *error = NULL;
	double value_double      = 7.0;
	float value_float        = 7.0;
	size_t data_size         = 7;
	uint64_t value_64bit     = 7;
	uint32_t value_32bit     = 7;
	uint16_t value_16bit     = 7;
	uint8_t value_8bit       = 7;
	int result               = 0;

	ESEDB_TEST_FILE_IMAGE_ASSERT_ERROR(
	 libesedb_multi_value_get_value_8bit(
	  multi_value,
	  0,
	  &value_8bit,
	  &error ) );

	ESEDB_TEST_FILE_IMAGE_ASSERT_ERROR(
	 libesedb_multi_value_get_value_16bit(
	  multi_value,
	  0,
	  &value_16bit,
	  &error ) );

	ESEDB_TEST_FILE_IMAGE_ASSERT_ERROR(
	 libesedb_multi_value_get_value_32bit(
	  multi_value,
	  0,
	  &value_32bit,
	  &error ) );

	ESEDB_TEST_FILE_IMAGE_ASSERT_ERROR(
	 libesedb_multi_value_get_value_64bit(
	  multi_value,
	  0,
	  &value_64bit,
	  &error ) );

	ESEDB_TEST_FILE_IMAGE_ASSERT_ERROR(
	 libesedb_multi_value_get_value_filetime(
	  multi_value,
	  0,
	  &value_64bit,
	  &error ) );

	ESEDB_TEST_FILE_IMAGE_ASSERT_ERROR(
	 libesedb_multi_value_get_value_floating_point_32bit(
	  multi_value,
	  0,
	  &value_float,
	  &error ) );

	ESEDB_TEST_FILE_IMAGE_ASSERT_ERROR(
	 libesedb_multi_value_get_value_floating_point_64bit(
	  multi_value,
	  0,
	  &value_double,
	  &error ) );

	ESEDB_TEST_FILE_IMAGE_ASSERT_ERROR(
	 libesedb_multi_value_get_value_utf8_string_size(
	  multi_value,
	  0,
	  &data_size,
	  &error ) );

	ESEDB_TEST_FILE_IMAGE_ASSERT_ERROR(
	 libesedb_multi_value_get_value_utf8_string(
	  multi_value,
	  0,
	  data,
	  64,
	  &error ) );

	ESEDB_TEST_FILE_IMAGE_ASSERT_ERROR(
	 libesedb_multi_value_get_value_utf16_string_size(
	  multi_value,
	  0,
	  &data_size,
	  &error ) );

	ESEDB_TEST_FILE_IMAGE_ASSERT_ERROR(
	 libesedb_multi_value_get_value_utf16_string(
	  multi_value,
	  0,
	  utf16_string,
	  64,
	  &error ) );

	ESEDB_TEST_FILE_IMAGE_ASSERT_ERROR(
	 libesedb_multi_value_get_value_binary_data_size(
	  multi_value,
	  0,
	  &data_size,
	  &error ) );

	ESEDB_TEST_FILE_IMAGE_ASSERT_ERROR(
	 libesedb_multi_value_get_value_binary_data(
	  multi_value,
	  0,
	  data,
	  64,
	  &error ) );

	ESEDB_TEST_ASSERT_EQUAL_SIZE(
	 "data_size",
	 data_size,
	 (size_t) 7 );
	ESEDB_TEST_ASSERT_EQUAL_FLOAT(
	 "value_double",
	 value_double,
	 7.0 );
	ESEDB_TEST_ASSERT_EQUAL_FLOAT(
	 "value_float",
	 (double) value_float,
	 7.0 );
	ESEDB_TEST_ASSERT_EQUAL_UINT64(
	 "value_64bit",
	 value_64bit,
	 (uint64_t) 7 );
	ESEDB_TEST_ASSERT_EQUAL_UINT32(
	 "value_32bit",
	 value_32bit,
	 (uint32_t) 7 );
	ESEDB_TEST_ASSERT_EQUAL_UINT16(
	 "value_16bit",
	 value_16bit,
	 7 );
	ESEDB_TEST_ASSERT_EQUAL_UINT8(
	 "value_8bit",
	 value_8bit,
	 7 );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the record functions with a record of which an internal value is missing
 * Returns 1 if successful or 0 if not
 */
int esedb_test_file_image_unreadable_record(
     void )
{
	esedb_test_file_image_objects_t objects;

	libcdata_array_t *empty_array     = NULL;
	libcdata_array_t *null_array      = NULL;
	libcerror_error_t *error          = NULL;
	libesedb_long_value_t *long_value = NULL;
	intptr_t *saved_pointer           = NULL;
	void *pointer_reference           = NULL;
	uint32_t value_32bit              = 7;
	int number_of_entries             = 7;
	int result                        = 0;

	result = esedb_test_file_image_objects_open(
	          &objects,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libcdata_array_initialize(
	          &empty_array,
	          0,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libcdata_array_initialize(
	          &null_array,
	          20,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* An array without values
	 */
	pointer_reference = &( ( (libesedb_internal_record_t *) objects.record )->values_array );

	esedb_test_file_image_remove_pointer(
	 pointer_reference,
	 &saved_pointer );

	( (libesedb_internal_record_t *) objects.record )->values_array = empty_array;

	result = esedb_test_file_image_unreadable_record_values(
	          objects.record );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = esedb_test_file_image_unreadable_record_data(
	          objects.record );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	esedb_test_file_image_restore_pointer(
	 pointer_reference,
	 &saved_pointer );

	pointer_reference = NULL;

	/* An array with values that are missing
	 */
	pointer_reference = &( ( (libesedb_internal_record_t *) objects.record )->values_array );

	esedb_test_file_image_remove_pointer(
	 pointer_reference,
	 &saved_pointer );

	( (libesedb_internal_record_t *) objects.record )->values_array = null_array;

	result = esedb_test_file_image_unreadable_record_values(
	          objects.record );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = esedb_test_file_image_unreadable_record_data(
	          objects.record );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	esedb_test_file_image_restore_pointer(
	 pointer_reference,
	 &saved_pointer );

	pointer_reference = NULL;

	/* A missing values array
	 */
	pointer_reference = &( ( (libesedb_internal_record_t *) objects.record )->values_array );

	esedb_test_file_image_remove_pointer(
	 pointer_reference,
	 &saved_pointer );

	result = esedb_test_file_image_unreadable_record_values(
	          objects.record );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = esedb_test_file_image_unreadable_record_data(
	          objects.record );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_FILE_IMAGE_ASSERT_ERROR(
	 libesedb_record_get_number_of_values(
	  objects.record,
	  &number_of_entries,
	  &error ) );

	esedb_test_file_image_restore_pointer(
	 pointer_reference,
	 &saved_pointer );

	pointer_reference = NULL;

	/* Column definitions that are missing
	 */
	pointer_reference = &( ( (libesedb_internal_record_t *) objects.record )->table_definition->column_catalog_definition_array );

	esedb_test_file_image_remove_pointer(
	 pointer_reference,
	 &saved_pointer );

	( (libesedb_internal_record_t *) objects.record )->table_definition->column_catalog_definition_array = null_array;

	result = esedb_test_file_image_unreadable_record_values(
	          objects.record );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = esedb_test_file_image_unreadable_record_column_names(
	          objects.record );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_FILE_IMAGE_ASSERT_ERROR(
	 libesedb_record_get_column_identifier(
	  objects.record,
	  0,
	  &value_32bit,
	  &error ) );

	ESEDB_TEST_FILE_IMAGE_ASSERT_ERROR(
	 libesedb_record_get_column_type(
	  objects.record,
	  0,
	  &value_32bit,
	  &error ) );

	esedb_test_file_image_restore_pointer(
	 pointer_reference,
	 &saved_pointer );

	pointer_reference = NULL;

	/* A missing table definition
	 */
	pointer_reference = &( ( (libesedb_internal_record_t *) objects.record )->table_definition );

	esedb_test_file_image_remove_pointer(
	 pointer_reference,
	 &saved_pointer );

	result = esedb_test_file_image_unreadable_record_values(
	          objects.record );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = esedb_test_file_image_unreadable_record_column_names(
	          objects.record );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_FILE_IMAGE_ASSERT_ERROR(
	 libesedb_record_get_column_identifier(
	  objects.record,
	  0,
	  &value_32bit,
	  &error ) );

	ESEDB_TEST_FILE_IMAGE_ASSERT_ERROR(
	 libesedb_record_get_column_type(
	  objects.record,
	  0,
	  &value_32bit,
	  &error ) );

	esedb_test_file_image_restore_pointer(
	 pointer_reference,
	 &saved_pointer );

	pointer_reference = NULL;

	/* A missing IO handle
	 */
	pointer_reference = &( ( (libesedb_internal_record_t *) objects.record )->io_handle );

	esedb_test_file_image_remove_pointer(
	 pointer_reference,
	 &saved_pointer );

	result = esedb_test_file_image_unreadable_record_column_names(
	          objects.record );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_FILE_IMAGE_ASSERT_ERROR(
	 libesedb_record_get_long_value(
	  objects.record,
	  19,
	  &long_value,
	  &error ) );

	esedb_test_file_image_restore_pointer(
	 pointer_reference,
	 &saved_pointer );

	pointer_reference = NULL;

	ESEDB_TEST_ASSERT_IS_NULL(
	 "long_value",
	 long_value );
	ESEDB_TEST_ASSERT_EQUAL_UINT32(
	 "value_32bit",
	 value_32bit,
	 (uint32_t) 7 );
	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "number_of_entries",
	 number_of_entries,
	 7 );

	result = libcdata_array_free(
	          &null_array,
	          NULL,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libcdata_array_free(
	          &empty_array,
	          NULL,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = esedb_test_file_image_objects_free(
	          &objects,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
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
	if( pointer_reference != NULL )
	{
		esedb_test_file_image_restore_pointer(
		 pointer_reference,
		 &saved_pointer );
	}
	if( null_array != NULL )
	{
		libcdata_array_free(
		 &null_array,
		 NULL,
		 NULL );
	}
	if( empty_array != NULL )
	{
		libcdata_array_free(
		 &empty_array,
		 NULL,
		 NULL );
	}
	esedb_test_file_image_objects_free(
	 &objects,
	 NULL );

	return( 0 );
}

/* Tests the table functions with a table of which an internal value is missing
 * Returns 1 if successful or 0 if not
 */
int esedb_test_file_image_unreadable_table(
     void )
{
	esedb_test_file_image_objects_t objects;

	libcerror_error_t *error  = NULL;
	libesedb_column_t *column = NULL;
	libesedb_index_t *index   = NULL;
	libesedb_record_t *record = NULL;
	intptr_t *saved_pointer   = NULL;
	void *pointer_reference   = NULL;
	uint32_t value_32bit      = 7;
	int number_of_entries     = 7;
	int result                = 0;

	result = esedb_test_file_image_objects_open(
	          &objects,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* A missing table definition
	 */
	pointer_reference = &( ( (libesedb_internal_table_t *) objects.table )->table_definition );

	esedb_test_file_image_remove_pointer(
	 pointer_reference,
	 &saved_pointer );

	result = esedb_test_file_image_unreadable_table_names(
	          objects.table );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_FILE_IMAGE_ASSERT_ERROR(
	 libesedb_table_get_identifier(
	  objects.table,
	  &value_32bit,
	  &error ) );

	ESEDB_TEST_FILE_IMAGE_ASSERT_ERROR(
	 libesedb_table_get_number_of_columns(
	  objects.table,
	  &number_of_entries,
	  0,
	  &error ) );

	ESEDB_TEST_FILE_IMAGE_ASSERT_ERROR(
	 libesedb_table_get_column(
	  objects.table,
	  0,
	  &column,
	  0,
	  &error ) );

	ESEDB_TEST_FILE_IMAGE_ASSERT_ERROR(
	 libesedb_table_get_number_of_indexes(
	  objects.table,
	  &number_of_entries,
	  &error ) );

	ESEDB_TEST_FILE_IMAGE_ASSERT_ERROR(
	 libesedb_table_get_index(
	  objects.table,
	  0,
	  &index,
	  &error ) );

	ESEDB_TEST_FILE_IMAGE_ASSERT_ERROR(
	 libesedb_table_get_record(
	  objects.table,
	  0,
	  &record,
	  &error ) );

	esedb_test_file_image_restore_pointer(
	 pointer_reference,
	 &saved_pointer );

	pointer_reference = NULL;

	/* A missing catalog definition
	 */
	pointer_reference = &( ( (libesedb_internal_table_t *) objects.table )->table_definition->table_catalog_definition );

	esedb_test_file_image_remove_pointer(
	 pointer_reference,
	 &saved_pointer );

	result = esedb_test_file_image_unreadable_table_names(
	          objects.table );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_FILE_IMAGE_ASSERT_ERROR(
	 libesedb_table_get_identifier(
	  objects.table,
	  &value_32bit,
	  &error ) );

	ESEDB_TEST_FILE_IMAGE_ASSERT_ERROR(
	 libesedb_table_get_record(
	  objects.table,
	  0,
	  &record,
	  &error ) );

	esedb_test_file_image_restore_pointer(
	 pointer_reference,
	 &saved_pointer );

	pointer_reference = NULL;

	/* A missing column definitions array
	 */
	pointer_reference = &( ( (libesedb_internal_table_t *) objects.table )->table_definition->column_catalog_definition_array );

	esedb_test_file_image_remove_pointer(
	 pointer_reference,
	 &saved_pointer );

	ESEDB_TEST_FILE_IMAGE_ASSERT_ERROR(
	 libesedb_table_get_number_of_columns(
	  objects.table,
	  &number_of_entries,
	  0,
	  &error ) );

	ESEDB_TEST_FILE_IMAGE_ASSERT_ERROR(
	 libesedb_table_get_column(
	  objects.table,
	  0,
	  &column,
	  0,
	  &error ) );

	ESEDB_TEST_FILE_IMAGE_ASSERT_ERROR(
	 libesedb_table_get_record(
	  objects.table,
	  0,
	  &record,
	  &error ) );

	esedb_test_file_image_restore_pointer(
	 pointer_reference,
	 &saved_pointer );

	pointer_reference = NULL;

	/* A missing index definitions array
	 */
	pointer_reference = &( ( (libesedb_internal_table_t *) objects.table )->table_definition->index_catalog_definition_array );

	esedb_test_file_image_remove_pointer(
	 pointer_reference,
	 &saved_pointer );

	ESEDB_TEST_FILE_IMAGE_ASSERT_ERROR(
	 libesedb_table_get_number_of_indexes(
	  objects.table,
	  &number_of_entries,
	  &error ) );

	ESEDB_TEST_FILE_IMAGE_ASSERT_ERROR(
	 libesedb_table_get_index(
	  objects.table,
	  0,
	  &index,
	  &error ) );

	esedb_test_file_image_restore_pointer(
	 pointer_reference,
	 &saved_pointer );

	pointer_reference = NULL;

	/* A missing IO handle
	 */
	pointer_reference = &( ( (libesedb_internal_table_t *) objects.table )->io_handle );

	esedb_test_file_image_remove_pointer(
	 pointer_reference,
	 &saved_pointer );

	result = esedb_test_file_image_unreadable_table_names(
	          objects.table );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_FILE_IMAGE_ASSERT_ERROR(
	 libesedb_table_get_column(
	  objects.table,
	  0,
	  &column,
	  0,
	  &error ) );

	ESEDB_TEST_FILE_IMAGE_ASSERT_ERROR(
	 libesedb_table_get_index(
	  objects.table,
	  0,
	  &index,
	  &error ) );

	ESEDB_TEST_FILE_IMAGE_ASSERT_ERROR(
	 libesedb_table_get_record(
	  objects.table,
	  0,
	  &record,
	  &error ) );

	esedb_test_file_image_restore_pointer(
	 pointer_reference,
	 &saved_pointer );

	pointer_reference = NULL;

	/* A missing page tree
	 */
	pointer_reference = &( ( (libesedb_internal_table_t *) objects.table )->table_page_tree );

	esedb_test_file_image_remove_pointer(
	 pointer_reference,
	 &saved_pointer );

	ESEDB_TEST_FILE_IMAGE_ASSERT_ERROR(
	 libesedb_table_get_number_of_records(
	  objects.table,
	  &number_of_entries,
	  &error ) );

	ESEDB_TEST_FILE_IMAGE_ASSERT_ERROR(
	 libesedb_table_get_record(
	  objects.table,
	  0,
	  &record,
	  &error ) );

	esedb_test_file_image_restore_pointer(
	 pointer_reference,
	 &saved_pointer );

	pointer_reference = NULL;

	/* A missing pages vector
	 */
	pointer_reference = &( ( (libesedb_internal_table_t *) objects.table )->pages_vector );

	esedb_test_file_image_remove_pointer(
	 pointer_reference,
	 &saved_pointer );

	ESEDB_TEST_FILE_IMAGE_ASSERT_ERROR(
	 libesedb_table_get_record(
	  objects.table,
	  0,
	  &record,
	  &error ) );

	esedb_test_file_image_restore_pointer(
	 pointer_reference,
	 &saved_pointer );

	pointer_reference = NULL;

	ESEDB_TEST_ASSERT_IS_NULL(
	 "column",
	 column );
	ESEDB_TEST_ASSERT_IS_NULL(
	 "index",
	 index );
	ESEDB_TEST_ASSERT_IS_NULL(
	 "record",
	 record );
	ESEDB_TEST_ASSERT_EQUAL_UINT32(
	 "value_32bit",
	 value_32bit,
	 (uint32_t) 7 );
	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "number_of_entries",
	 number_of_entries,
	 7 );

	result = esedb_test_file_image_objects_free(
	          &objects,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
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
	if( pointer_reference != NULL )
	{
		esedb_test_file_image_restore_pointer(
		 pointer_reference,
		 &saved_pointer );
	}
	esedb_test_file_image_objects_free(
	 &objects,
	 NULL );

	return( 0 );
}

/* Tests the column and index functions with objects of which an internal value is missing
 * Returns 1 if successful or 0 if not
 */
int esedb_test_file_image_unreadable_column_and_index(
     void )
{
	esedb_test_file_image_objects_t objects;

	libcerror_error_t *error  = NULL;
	libesedb_record_t *record = NULL;
	intptr_t *saved_pointer   = NULL;
	void *pointer_reference   = NULL;
	uint32_t value_32bit      = 7;
	int number_of_entries     = 7;
	int result                = 0;

	result = esedb_test_file_image_objects_open(
	          &objects,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* A column with a missing IO handle
	 */
	pointer_reference = &( ( (libesedb_internal_column_t *) objects.column )->io_handle );

	esedb_test_file_image_remove_pointer(
	 pointer_reference,
	 &saved_pointer );

	result = esedb_test_file_image_unreadable_column_names(
	          objects.column );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	esedb_test_file_image_restore_pointer(
	 pointer_reference,
	 &saved_pointer );

	pointer_reference = NULL;

	/* A column with a missing catalog definition
	 */
	pointer_reference = &( ( (libesedb_internal_column_t *) objects.column )->catalog_definition );

	esedb_test_file_image_remove_pointer(
	 pointer_reference,
	 &saved_pointer );

	result = esedb_test_file_image_unreadable_column_names(
	          objects.column );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_FILE_IMAGE_ASSERT_ERROR(
	 libesedb_column_get_identifier(
	  objects.column,
	  &value_32bit,
	  &error ) );

	ESEDB_TEST_FILE_IMAGE_ASSERT_ERROR(
	 libesedb_column_get_type(
	  objects.column,
	  &value_32bit,
	  &error ) );

	esedb_test_file_image_restore_pointer(
	 pointer_reference,
	 &saved_pointer );

	pointer_reference = NULL;

	/* An index with a missing IO handle
	 */
	pointer_reference = &( ( (libesedb_internal_index_t *) objects.index )->io_handle );

	esedb_test_file_image_remove_pointer(
	 pointer_reference,
	 &saved_pointer );

	result = esedb_test_file_image_unreadable_index_names(
	          objects.index );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_FILE_IMAGE_ASSERT_ERROR(
	 libesedb_index_get_record(
	  objects.index,
	  0,
	  &record,
	  &error ) );

	esedb_test_file_image_restore_pointer(
	 pointer_reference,
	 &saved_pointer );

	pointer_reference = NULL;

	/* An index with a missing catalog definition
	 */
	pointer_reference = &( ( (libesedb_internal_index_t *) objects.index )->index_catalog_definition );

	esedb_test_file_image_remove_pointer(
	 pointer_reference,
	 &saved_pointer );

	result = esedb_test_file_image_unreadable_index_names(
	          objects.index );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_FILE_IMAGE_ASSERT_ERROR(
	 libesedb_index_get_identifier(
	  objects.index,
	  &value_32bit,
	  &error ) );

	esedb_test_file_image_restore_pointer(
	 pointer_reference,
	 &saved_pointer );

	pointer_reference = NULL;

	/* An index with a missing index page tree
	 */
	pointer_reference = &( ( (libesedb_internal_index_t *) objects.index )->index_page_tree );

	esedb_test_file_image_remove_pointer(
	 pointer_reference,
	 &saved_pointer );

	ESEDB_TEST_FILE_IMAGE_ASSERT_ERROR(
	 libesedb_index_get_number_of_records(
	  objects.index,
	  &number_of_entries,
	  &error ) );

	ESEDB_TEST_FILE_IMAGE_ASSERT_ERROR(
	 libesedb_index_get_record(
	  objects.index,
	  0,
	  &record,
	  &error ) );

	esedb_test_file_image_restore_pointer(
	 pointer_reference,
	 &saved_pointer );

	pointer_reference = NULL;

	/* An index with a missing table page tree
	 */
	pointer_reference = &( ( (libesedb_internal_index_t *) objects.index )->table_page_tree );

	esedb_test_file_image_remove_pointer(
	 pointer_reference,
	 &saved_pointer );

	ESEDB_TEST_FILE_IMAGE_ASSERT_ERROR(
	 libesedb_index_get_record(
	  objects.index,
	  0,
	  &record,
	  &error ) );

	esedb_test_file_image_restore_pointer(
	 pointer_reference,
	 &saved_pointer );

	pointer_reference = NULL;

	/* An index with a missing table definition
	 */
	pointer_reference = &( ( (libesedb_internal_index_t *) objects.index )->table_definition );

	esedb_test_file_image_remove_pointer(
	 pointer_reference,
	 &saved_pointer );

	ESEDB_TEST_FILE_IMAGE_ASSERT_ERROR(
	 libesedb_index_get_record(
	  objects.index,
	  0,
	  &record,
	  &error ) );

	esedb_test_file_image_restore_pointer(
	 pointer_reference,
	 &saved_pointer );

	pointer_reference = NULL;

	ESEDB_TEST_ASSERT_IS_NULL(
	 "record",
	 record );
	ESEDB_TEST_ASSERT_EQUAL_UINT32(
	 "value_32bit",
	 value_32bit,
	 (uint32_t) 7 );
	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "number_of_entries",
	 number_of_entries,
	 7 );

	result = esedb_test_file_image_objects_free(
	          &objects,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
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
	if( pointer_reference != NULL )
	{
		esedb_test_file_image_restore_pointer(
		 pointer_reference,
		 &saved_pointer );
	}
	esedb_test_file_image_objects_free(
	 &objects,
	 NULL );

	return( 0 );
}

/* Tests the long and multi value functions with objects of which an internal value is missing
 * Returns 1 if successful or 0 if not
 */
int esedb_test_file_image_unreadable_long_and_multi_value(
     void )
{
	esedb_test_file_image_objects_t objects;

	uint8_t data[ 64 ];

	libcerror_error_t *error   = NULL;
	intptr_t *saved_pointer    = NULL;
	void *pointer_reference    = NULL;
	size64_t data_segment_size = 7;
	size_t data_size           = 7;
	uint32_t column_type       = 7;
	int number_of_segments     = 7;
	int result                 = 0;

	result = esedb_test_file_image_objects_open(
	          &objects,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* A long value with a missing data segments list
	 */
	pointer_reference = &( ( (libesedb_internal_long_value_t *) objects.long_value )->data_segments_list );

	esedb_test_file_image_remove_pointer(
	 pointer_reference,
	 &saved_pointer );

	result = esedb_test_file_image_unreadable_long_value(
	          objects.long_value );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_FILE_IMAGE_ASSERT_ERROR(
	 libesedb_long_value_get_number_of_data_segments(
	  objects.long_value,
	  &number_of_segments,
	  &error ) );

	ESEDB_TEST_FILE_IMAGE_ASSERT_ERROR(
	 libesedb_long_value_get_data_segment_size(
	  objects.long_value,
	  0,
	  &data_segment_size,
	  &error ) );

	ESEDB_TEST_FILE_IMAGE_ASSERT_ERROR(
	 libesedb_long_value_get_data_segment(
	  objects.long_value,
	  0,
	  data,
	  64,
	  &error ) );

	esedb_test_file_image_restore_pointer(
	 pointer_reference,
	 &saved_pointer );

	pointer_reference = NULL;

	/* A long value with a missing data segments cache
	 */
	pointer_reference = &( ( (libesedb_internal_long_value_t *) objects.long_value )->data_segments_cache );

	esedb_test_file_image_remove_pointer(
	 pointer_reference,
	 &saved_pointer );

	result = esedb_test_file_image_unreadable_long_value(
	          objects.long_value );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_FILE_IMAGE_ASSERT_ERROR(
	 libesedb_long_value_get_data_segment_size(
	  objects.long_value,
	  0,
	  &data_segment_size,
	  &error ) );

	ESEDB_TEST_FILE_IMAGE_ASSERT_ERROR(
	 libesedb_long_value_get_data_segment(
	  objects.long_value,
	  0,
	  data,
	  64,
	  &error ) );

	esedb_test_file_image_restore_pointer(
	 pointer_reference,
	 &saved_pointer );

	pointer_reference = NULL;

	/* A long value with a missing column definition
	 */
	pointer_reference = &( ( (libesedb_internal_long_value_t *) objects.long_value )->column_catalog_definition );

	esedb_test_file_image_remove_pointer(
	 pointer_reference,
	 &saved_pointer );

	result = esedb_test_file_image_unreadable_long_value(
	          objects.long_value );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	esedb_test_file_image_restore_pointer(
	 pointer_reference,
	 &saved_pointer );

	pointer_reference = NULL;

	/* A long value with a missing IO handle
	 */
	pointer_reference = &( ( (libesedb_internal_long_value_t *) objects.long_value )->io_handle );

	esedb_test_file_image_remove_pointer(
	 pointer_reference,
	 &saved_pointer );

	result = esedb_test_file_image_unreadable_long_value(
	          objects.long_value );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	esedb_test_file_image_restore_pointer(
	 pointer_reference,
	 &saved_pointer );

	pointer_reference = NULL;

	/* A multi value with a missing record value
	 */
	pointer_reference = &( ( (libesedb_internal_multi_value_t *) objects.multi_value )->record_value );

	esedb_test_file_image_remove_pointer(
	 pointer_reference,
	 &saved_pointer );

	result = esedb_test_file_image_unreadable_multi_value(
	          objects.multi_value );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_FILE_IMAGE_ASSERT_ERROR(
	 libesedb_multi_value_get_value_data_size(
	  objects.multi_value,
	  0,
	  &data_size,
	  &error ) );

	ESEDB_TEST_FILE_IMAGE_ASSERT_ERROR(
	 libesedb_multi_value_get_value_data(
	  objects.multi_value,
	  0,
	  data,
	  64,
	  &error ) );

	esedb_test_file_image_restore_pointer(
	 pointer_reference,
	 &saved_pointer );

	pointer_reference = NULL;

	/* A multi value with a missing column definition
	 */
	pointer_reference = &( ( (libesedb_internal_multi_value_t *) objects.multi_value )->column_catalog_definition );

	esedb_test_file_image_remove_pointer(
	 pointer_reference,
	 &saved_pointer );

	result = esedb_test_file_image_unreadable_multi_value(
	          objects.multi_value );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_FILE_IMAGE_ASSERT_ERROR(
	 libesedb_multi_value_get_column_type(
	  objects.multi_value,
	  &column_type,
	  &error ) );

	esedb_test_file_image_restore_pointer(
	 pointer_reference,
	 &saved_pointer );

	pointer_reference = NULL;

	ESEDB_TEST_ASSERT_EQUAL_SIZE(
	 "data_size",
	 data_size,
	 (size_t) 7 );
	ESEDB_TEST_ASSERT_EQUAL_UINT32(
	 "column_type",
	 column_type,
	 (uint32_t) 7 );
	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "number_of_segments",
	 number_of_segments,
	 7 );

	result = esedb_test_file_image_objects_free(
	          &objects,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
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
	if( pointer_reference != NULL )
	{
		esedb_test_file_image_restore_pointer(
		 pointer_reference,
		 &saved_pointer );
	}
	esedb_test_file_image_objects_free(
	 &objects,
	 NULL );

	return( 0 );
}

/* Tests the file functions with a file of which an internal value is missing
 * Returns 1 if successful or 0 if not
 */
int esedb_test_file_image_unreadable_file(
     void )
{
	esedb_test_file_image_objects_t objects;

	uint16_t utf16_name[ 4 ] = { 'M', 'a', 'i', 'n' };

	libcerror_error_t *error = NULL;
	libesedb_table_t *table  = NULL;
	intptr_t *saved_pointer  = NULL;
	void *pointer_reference  = NULL;
	uint32_t value_32bit     = 7;
	int number_of_tables     = 7;
	int result               = 0;

	result = esedb_test_file_image_objects_open(
	          &objects,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* A missing IO handle
	 */
	pointer_reference = &( ( (libesedb_internal_file_t *) objects.file )->io_handle );

	esedb_test_file_image_remove_pointer(
	 pointer_reference,
	 &saved_pointer );

	ESEDB_TEST_FILE_IMAGE_ASSERT_ERROR(
	 libesedb_file_get_table(
	  objects.file,
	  0,
	  &table,
	  &error ) );

	ESEDB_TEST_FILE_IMAGE_ASSERT_ERROR(
	 libesedb_file_get_table_by_utf8_name(
	  objects.file,
	  (const uint8_t *) "Main",
	  4,
	  &table,
	  &error ) );

	ESEDB_TEST_FILE_IMAGE_ASSERT_ERROR(
	 libesedb_file_get_table_by_utf16_name(
	  objects.file,
	  utf16_name,
	  4,
	  &table,
	  &error ) );

	ESEDB_TEST_FILE_IMAGE_ASSERT_ERROR(
	 libesedb_file_get_type(
	  objects.file,
	  &value_32bit,
	  &error ) );

	ESEDB_TEST_FILE_IMAGE_ASSERT_ERROR(
	 libesedb_file_get_page_size(
	  objects.file,
	  &value_32bit,
	  &error ) );

	ESEDB_TEST_FILE_IMAGE_ASSERT_ERROR(
	 libesedb_file_get_database_state(
	  objects.file,
	  &value_32bit,
	  &error ) );

	ESEDB_TEST_FILE_IMAGE_ASSERT_ERROR(
	 libesedb_file_get_format_version(
	  objects.file,
	  &value_32bit,
	  &value_32bit,
	  &error ) );

	ESEDB_TEST_FILE_IMAGE_ASSERT_ERROR(
	 libesedb_file_get_creation_format_version(
	  objects.file,
	  &value_32bit,
	  &value_32bit,
	  &error ) );

	ESEDB_TEST_FILE_IMAGE_ASSERT_ERROR(
	 libesedb_file_signal_abort(
	  objects.file,
	  &error ) );

	esedb_test_file_image_restore_pointer(
	 pointer_reference,
	 &saved_pointer );

	pointer_reference = NULL;

	/* A missing table definitions array of the catalog
	 */
	pointer_reference = &( ( (libesedb_internal_file_t *) objects.file )->catalog->table_definition_array );

	esedb_test_file_image_remove_pointer(
	 pointer_reference,
	 &saved_pointer );

	ESEDB_TEST_FILE_IMAGE_ASSERT_ERROR(
	 libesedb_file_get_number_of_tables(
	  objects.file,
	  &number_of_tables,
	  &error ) );

	ESEDB_TEST_FILE_IMAGE_ASSERT_ERROR(
	 libesedb_file_get_table(
	  objects.file,
	  0,
	  &table,
	  &error ) );

	ESEDB_TEST_FILE_IMAGE_ASSERT_ERROR(
	 libesedb_file_get_table_by_utf8_name(
	  objects.file,
	  (const uint8_t *) "Main",
	  4,
	  &table,
	  &error ) );

	ESEDB_TEST_FILE_IMAGE_ASSERT_ERROR(
	 libesedb_file_get_table_by_utf16_name(
	  objects.file,
	  utf16_name,
	  4,
	  &table,
	  &error ) );

	esedb_test_file_image_restore_pointer(
	 pointer_reference,
	 &saved_pointer );

	pointer_reference = NULL;

	ESEDB_TEST_ASSERT_IS_NULL(
	 "table",
	 table );
	ESEDB_TEST_ASSERT_EQUAL_UINT32(
	 "value_32bit",
	 value_32bit,
	 (uint32_t) 7 );
	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "number_of_tables",
	 number_of_tables,
	 7 );

	result = esedb_test_file_image_objects_free(
	          &objects,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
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
	if( pointer_reference != NULL )
	{
		esedb_test_file_image_restore_pointer(
		 pointer_reference,
		 &saved_pointer );
	}
	esedb_test_file_image_objects_free(
	 &objects,
	 NULL );

	return( 0 );
}

/* Tests reading a data definition that does not match its page
 * Returns 1 if successful or 0 if not
 */
int esedb_test_file_image_data_definition_locations(
     void )
{
	esedb_test_file_image_objects_t objects;
	libesedb_data_definition_t data_definitions[ 4 ];

	libcdata_array_t *values_array              = NULL;
	libcerror_error_t *error                    = NULL;
	libesedb_internal_record_t *internal_record = NULL;
	uint32_t next_segment_offset                = 0;
	uint8_t record_flags                        = 0;
	int definition_index                        = 0;
	int result                                  = 0;

	result = esedb_test_file_image_objects_open(
	          &objects,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libcdata_array_initialize(
	          &values_array,
	          0,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	internal_record = (libesedb_internal_record_t *) objects.record;

	for( definition_index = 0;
	     definition_index < 4;
	     definition_index++ )
	{
		data_definitions[ definition_index ] = *( internal_record->data_definition );
	}
	/* A page value that does not exist
	 */
	data_definitions[ 0 ].page_value_index = 999;

	/* A data offset before the page value
	 */
	data_definitions[ 1 ].data_offset = 0;

	/* A data offset after the page value
	 */
	data_definitions[ 2 ].data_offset = 0xffff;

	/* A page that does not exist
	 */
	data_definitions[ 3 ].page_offset = (off64_t) 1000 * 4096;

	for( definition_index = 0;
	     definition_index < 4;
	     definition_index++ )
	{
		ESEDB_TEST_FILE_IMAGE_ASSERT_ERROR(
		 libesedb_data_definition_read_record(
		  &( data_definitions[ definition_index ] ),
		  objects.file_io_handle,
		  internal_record->io_handle,
		  internal_record->pages_vector,
		  internal_record->pages_cache,
		  internal_record->table_definition,
		  NULL,
		  values_array,
		  &record_flags,
		  &error ) );

		ESEDB_TEST_FILE_IMAGE_ASSERT_ERROR(
		 libesedb_data_definition_read_long_value(
		  &( data_definitions[ definition_index ] ),
		  objects.file_io_handle,
		  internal_record->pages_vector,
		  internal_record->pages_cache,
		  &error ) );

		ESEDB_TEST_FILE_IMAGE_ASSERT_ERROR(
		 libesedb_data_definition_read_long_value_segment(
		  &( data_definitions[ definition_index ] ),
		  objects.file_io_handle,
		  internal_record->io_handle,
		  internal_record->pages_vector,
		  internal_record->pages_cache,
		  0,
		  NULL,
		  &next_segment_offset,
		  &error ) );
	}
	result = libcdata_array_free(
	          &values_array,
	          NULL,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = esedb_test_file_image_objects_free(
	          &objects,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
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
	if( values_array != NULL )
	{
		libcdata_array_free(
		 &values_array,
		 NULL,
		 NULL );
	}
	esedb_test_file_image_objects_free(
	 &objects,
	 NULL );

	return( 0 );
}

#endif /* defined( __GNUC__ ) && !defined( LIBESEDB_DLL_IMPORT ) */

/* Tests that every failure of the file IO handle is reported
 * Returns 1 if successful or 0 if not
 */
int esedb_test_file_image_io_failures(
     int variant )
{
	size_t data_size           = 0;
	uint64_t digest            = 0;
	uint64_t expected_digest   = 0;
	int failure_triggered      = 0;
	int operations_before_fail = 0;
	int result                 = 0;

	data_size = (size_t) esedb_test_file_image_variants[ variant ][ 0 ] * ESEDB_TEST_DATABASE_IMAGE_NUMBER_OF_PAGES;

	result = esedb_test_database_image_build(
	          esedb_test_file_image_data,
	          sizeof( esedb_test_file_image_data ),
	          esedb_test_file_image_variants[ variant ][ 0 ],
	          esedb_test_file_image_variants[ variant ][ 1 ] );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = esedb_test_file_image_read_data(
	          data_size,
	          -1,
	          NULL,
	          &expected_digest );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	for( operations_before_fail = 0;
	     operations_before_fail < 10000;
	     operations_before_fail++ )
	{
		result = esedb_test_file_image_read_data(
		          data_size,
		          operations_before_fail,
		          &failure_triggered,
		          &digest );

		if( failure_triggered == 0 )
		{
			break;
		}
		/* A failure that the library recovers from must not change the values read
		 */
		if( result != -1 )
		{
			ESEDB_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );
			ESEDB_TEST_ASSERT_EQUAL_UINT64(
			 "digest",
			 digest,
			 expected_digest );
		}
	}
	ESEDB_TEST_ASSERT_GREATER_THAN_INT(
	 "operations_before_fail",
	 operations_before_fail,
	 10 );
	ESEDB_TEST_ASSERT_LESS_THAN_INT(
	 "operations_before_fail",
	 operations_before_fail,
	 10000 );

	return( 1 );

on_error:
	return( 0 );
}

/* Tests reading a truncated database image
 * Returns 1 if successful or 0 if not
 */
int esedb_test_file_image_truncated(
     void )
{
	uint64_t digest          = 0;
	uint64_t expected_digest = 0;
	size_t data_size         = 0;
	int number_of_failures   = 0;
	int result               = 0;

	result = esedb_test_database_image_build(
	          esedb_test_file_image_data,
	          sizeof( esedb_test_file_image_data ),
	          4096,
	          0x11 );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = esedb_test_file_image_read_data(
	          4096 * ESEDB_TEST_DATABASE_IMAGE_NUMBER_OF_PAGES,
	          -1,
	          NULL,
	          &expected_digest );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	for( data_size = 0;
	     data_size < 4096 * ESEDB_TEST_DATABASE_IMAGE_NUMBER_OF_PAGES;
	     data_size += 512 )
	{
		result = esedb_test_file_image_read_data(
		          data_size,
		          -1,
		          NULL,
		          &digest );

		if( result == -1 )
		{
			number_of_failures++;
		}
		else
		{
			ESEDB_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );
			ESEDB_TEST_ASSERT_EQUAL_UINT64(
			 "digest",
			 digest,
			 expected_digest );
		}
	}
	/* Everything up to and including the backup catalog page is required
	 */
	ESEDB_TEST_ASSERT_GREATER_THAN_INT(
	 "number_of_failures",
	 number_of_failures,
	 ( 25 * 8 ) - 1 );

	return( 1 );

on_error:
	return( 0 );
}

/* The kinds of damage, which determine what the offset is relative to
 */
#define ESEDB_TEST_FILE_IMAGE_PAGE	0
#define ESEDB_TEST_FILE_IMAGE_VALUE	1
#define ESEDB_TEST_FILE_IMAGE_TAG	2

typedef struct esedb_test_file_image_damage esedb_test_file_image_damage_t;

struct esedb_test_file_image_damage
{
	/* The description
	 */
	const char *description;

	/* The kind of damage
	 */
	int kind;

	/* The page number
	 */
	uint32_t page_number;

	/* The page value index
	 */
	uint16_t value_index;

	/* The offset
	 */
	uint16_t offset;

	/* The number of bytes that are overwritten
	 */
	uint8_t size;

	/* The little-endian value that is written
	 */
	uint32_t value;
};

/* Damage that must be reported as an error
 */
esedb_test_file_image_damage_t esedb_test_file_image_damaged_values[] = {
	/* Page tags and page headers
	 */
	{ "number of page tags exceeds page", ESEDB_TEST_FILE_IMAGE_PAGE, 6, 0, 34, 2, 0xffff },
	{ "page tag offset out of bounds", ESEDB_TEST_FILE_IMAGE_TAG, 6, 1, 2, 2, 0x1ff0 },
	{ "page tag size out of bounds", ESEDB_TEST_FILE_IMAGE_TAG, 6, 1, 0, 2, 0x1fff },
	{ "table root page with unsupported flags", ESEDB_TEST_FILE_IMAGE_PAGE, 5, 0, 36, 4, 0x00001005UL },
	{ "long values root page without root flag", ESEDB_TEST_FILE_IMAGE_PAGE, 7, 0, 36, 4, 0x00000084UL },
	{ "index root page without root flag", ESEDB_TEST_FILE_IMAGE_PAGE, 9, 0, 36, 4, 0x00000042UL },
	{ "child page with unsupported flags", ESEDB_TEST_FILE_IMAGE_PAGE, 6, 0, 36, 4, 0x00001002UL },
	{ "previous page of leaf page is itself", ESEDB_TEST_FILE_IMAGE_PAGE, 6, 0, 16, 4, 6 },
	{ "next page of leaf page is itself", ESEDB_TEST_FILE_IMAGE_PAGE, 10, 0, 20, 4, 10 },
	{ "next page of catalog page is itself", ESEDB_TEST_FILE_IMAGE_PAGE, 4, 0, 20, 4, 4 },
	{ "next page of database page is itself", ESEDB_TEST_FILE_IMAGE_PAGE, 1, 0, 20, 4, 1 },
	{ "next page of catalog page does not exist", ESEDB_TEST_FILE_IMAGE_PAGE, 4, 0, 20, 4, 1000 },

	/* Page tree values
	 */
	{ "branch value too small", ESEDB_TEST_FILE_IMAGE_TAG, 5, 1, 0, 2, 1 },
	{ "branch value without child page number", ESEDB_TEST_FILE_IMAGE_TAG, 5, 1, 0, 2, 9 },
	{ "branch key size out of bounds", ESEDB_TEST_FILE_IMAGE_VALUE, 5, 1, 0, 2, 0xffff },
	{ "branch child page number zero", ESEDB_TEST_FILE_IMAGE_VALUE, 5, 1, 7, 4, 0 },
	{ "branch child page is the branch page", ESEDB_TEST_FILE_IMAGE_VALUE, 5, 1, 7, 4, 5 },
	{ "leaf key size out of bounds", ESEDB_TEST_FILE_IMAGE_VALUE, 6, 1, 0, 2, 0xffff },
	{ "common key size exceeds header value", ESEDB_TEST_FILE_IMAGE_VALUE, 6, 2, 0, 2, 100 },
	{ "database value key size out of bounds", ESEDB_TEST_FILE_IMAGE_VALUE, 1, 1, 0, 2, 0xffff },
	{ "catalog value key size out of bounds", ESEDB_TEST_FILE_IMAGE_VALUE, 4, 1, 0, 2, 0xffff },
	{ "index value key size out of bounds", ESEDB_TEST_FILE_IMAGE_VALUE, 9, 1, 0, 2, 0xffff },

	/* Catalog definitions
	 */
	{ "catalog definition too small", ESEDB_TEST_FILE_IMAGE_TAG, 4, 1, 0, 2, 8 },
	{ "catalog definition last fixed size type too small", ESEDB_TEST_FILE_IMAGE_VALUE, 4, 1, 6, 1, 4 },
	{ "catalog definition last fixed size type too large", ESEDB_TEST_FILE_IMAGE_VALUE, 4, 1, 6, 1, 14 },
	{ "catalog definition variable size types offset", ESEDB_TEST_FILE_IMAGE_VALUE, 4, 1, 8, 2, 0xffff },
	{ "catalog definition number of variable size types", ESEDB_TEST_FILE_IMAGE_VALUE, 4, 1, 7, 1, 255 },
	{ "catalog definition variable size type size", ESEDB_TEST_FILE_IMAGE_VALUE, 4, 1, 41, 2, 0x7fff },

	/* Records
	 */
	{ "record too small", ESEDB_TEST_FILE_IMAGE_TAG, 6, 1, 0, 2, 9 },
	{ "record fixed size values out of bounds", ESEDB_TEST_FILE_IMAGE_TAG, 6, 1, 0, 2, 40 },
	{ "record variable size offsets out of bounds", ESEDB_TEST_FILE_IMAGE_VALUE, 6, 1, 9, 2, 0xfff0 },
	{ "record variable size value out of bounds", ESEDB_TEST_FILE_IMAGE_VALUE, 6, 1, 77, 2, 0x7000 },
	{ "record variable size values decreasing", ESEDB_TEST_FILE_IMAGE_VALUE, 6, 1, 79, 2, 1 },
	{ "record tagged values too small", ESEDB_TEST_FILE_IMAGE_TAG, 6, 1, 0, 2, 98 },
	{ "record first tagged value offset too small", ESEDB_TEST_FILE_IMAGE_VALUE, 6, 1, 98, 2, 2 },
	{ "record first tagged value offset too large", ESEDB_TEST_FILE_IMAGE_VALUE, 6, 1, 98, 2, 0x3fff },
	{ "record tagged value offsets decreasing", ESEDB_TEST_FILE_IMAGE_VALUE, 6, 1, 102, 2, 4 },
	{ "record tagged value offset out of bounds", ESEDB_TEST_FILE_IMAGE_VALUE, 6, 1, 102, 2, 0x3fff },

	/* Branch values that are only read when a record is looked up
	 */
	{ "second branch value without child page number", ESEDB_TEST_FILE_IMAGE_TAG, 5, 2, 0, 2, 5 },
	{ "second branch child page number zero", ESEDB_TEST_FILE_IMAGE_VALUE, 5, 2, 2, 4, 0 },
	{ "second branch child page with unsupported flags", ESEDB_TEST_FILE_IMAGE_PAGE, 10, 0, 36, 4, 0x00001002UL },
	{ "page tags overlap the page header", ESEDB_TEST_FILE_IMAGE_PAGE, 6, 0, 34, 2, 1020 },

	/* Multi values and compressed values
	 */
	{ "multi value first offset too small", ESEDB_TEST_FILE_IMAGE_VALUE, 6, 1, 125, 2, 0 },
	{ "multi value first offset out of bounds", ESEDB_TEST_FILE_IMAGE_VALUE, 6, 1, 125, 2, 100 },
	{ "multi value offsets decreasing", ESEDB_TEST_FILE_IMAGE_VALUE, 6, 1, 127, 2, 1 },
	{ "compressed value with invalid LZXPRESS data", ESEDB_TEST_FILE_IMAGE_VALUE, 6, 1, 134, 1, 0x18 },

	/* Long values
	 */
	{ "long value header too small", ESEDB_TEST_FILE_IMAGE_TAG, 8, 1, 0, 2, 13 },
	{ "long value segment empty", ESEDB_TEST_FILE_IMAGE_TAG, 8, 2, 0, 2, 10 },
	{ "long value compressed segment too small", ESEDB_TEST_FILE_IMAGE_TAG, 16, 2, 0, 2, 12 },
	{ "long value compressed segment of size zero", ESEDB_TEST_FILE_IMAGE_VALUE, 16, 2, 11, 2, 0 },
	{ "long value key size out of bounds", ESEDB_TEST_FILE_IMAGE_VALUE, 8, 1, 0, 2, 0xffff }
};

/* Tests reading a database image with damaged values
 * Returns 1 if successful or 0 if not
 */
int esedb_test_file_image_damaged(
     void )
{
	esedb_test_file_image_damage_t *damage = NULL;
	uint8_t *data                          = NULL;
	uint64_t digest                        = 0;
	uint16_t value_offset                  = 0;
	size_t offset                          = 0;
	size_t page_size                       = 4096;
	int damage_index                       = 0;
	int number_of_damaged_values           = 0;
	int result                             = 0;
	uint8_t byte_index                     = 0;

	number_of_damaged_values = (int) ( sizeof( esedb_test_file_image_damaged_values ) / sizeof( esedb_test_file_image_damage_t ) );

	for( damage_index = 0;
	     damage_index < number_of_damaged_values;
	     damage_index++ )
	{
		damage = &( esedb_test_file_image_damaged_values[ damage_index ] );

		result = esedb_test_database_image_build(
		          esedb_test_file_image_data,
		          sizeof( esedb_test_file_image_data ),
		          (uint32_t) page_size,
		          0x11 );

		ESEDB_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		data = esedb_test_database_image_get_page(
		        esedb_test_file_image_data,
		        (uint32_t) page_size,
		        damage->page_number );

		offset = damage->offset;

		if( damage->kind != ESEDB_TEST_FILE_IMAGE_PAGE )
		{
			offset = page_size - ( ( (size_t) damage->value_index + 1 ) * 4 );

			if( damage->kind == ESEDB_TEST_FILE_IMAGE_TAG )
			{
				offset += damage->offset;
			}
			else
			{
				byte_stream_copy_to_uint16_little_endian(
				 &( data[ offset + 2 ] ),
				 value_offset );

				offset = (size_t) 40 + ( value_offset & 0x1fff ) + damage->offset;
			}
		}
		for( byte_index = 0;
		     byte_index < damage->size;
		     byte_index++ )
		{
			data[ offset + byte_index ] = (uint8_t) ( damage->value >> ( 8 * byte_index ) );
		}
		result = esedb_test_file_image_read_data(
		          page_size * ESEDB_TEST_DATABASE_IMAGE_NUMBER_OF_PAGES,
		          -1,
		          NULL,
		          &digest );

		if( result != -1 )
		{
			fprintf(
			 stdout,
			 "%s:%d damage not detected: %s\n",
			 __FILE__,
			 __LINE__,
			 damage->description );

			goto on_error;
		}
	}
	return( 1 );

on_error:
	return( 0 );
}

/* A value in the file header or backup file header and the expected result of opening the file
 */
typedef struct esedb_test_file_image_header_value esedb_test_file_image_header_value_t;

struct esedb_test_file_image_header_value
{
	/* The description
	 */
	const char *description;

	/* The header index, 0 for the file header and 1 for the backup file header
	 */
	int header_index;

	/* The offset
	 */
	uint16_t offset;

	/* The value
	 */
	uint32_t value;

	/* The expected result
	 */
	int expected_result;

	/* The expected number of tables
	 */
	int expected_number_of_tables;
};

esedb_test_file_image_header_value_t esedb_test_file_image_header_values[] = {
	{ "format version only in backup", 0, 8, 0, 1, 3 },
	{ "format revision only in backup", 0, 232, 0, 1, 3 },
	{ "format version differs in backup", 1, 8, 0x621, 1, 3 },
	{ "format revision differs in backup", 1, 232, 0x0c, 1, 3 },
	{ "streaming file", 0, 12, 1, 1, 0 },
	{ "unsupported format version", 0, 8, 0x621, -1, 0 },
	{ "unsupported page size", 0, 236, 0x3000, -1, 0 },
	{ "page size of 0", 0, 236, 0, -1, 0 },
	{ "invalid signature", 0, 4, 0, -1, 0 },
	{ "invalid backup signature", 1, 4, 0, -1, 0 }
};

/* Tests opening a database image with different file header values
 * Returns 1 if successful or 0 if not
 */
int esedb_test_file_image_header_values_open(
     void )
{
	esedb_test_file_image_header_value_t *header_value = NULL;
	libbfio_handle_t *file_io_handle                   = NULL;
	libcerror_error_t *error                           = NULL;
	libesedb_file_t *file                              = NULL;
	libesedb_table_t *table                            = NULL;
	uint16_t utf16_name[ 4 ]                           = { 'M', 'a', 'i', 'n' };
	size_t header_offset                               = 0;
	int number_of_header_values                        = 0;
	int number_of_tables                               = 0;
	int result                                         = 0;
	int value_index                                    = 0;

	number_of_header_values = (int) ( sizeof( esedb_test_file_image_header_values ) / sizeof( esedb_test_file_image_header_value_t ) );

	for( value_index = 0;
	     value_index < number_of_header_values;
	     value_index++ )
	{
		header_value  = &( esedb_test_file_image_header_values[ value_index ] );
		header_offset = (size_t) header_value->header_index * 4096;

		result = esedb_test_database_image_build(
		          esedb_test_file_image_data,
		          sizeof( esedb_test_file_image_data ),
		          4096,
		          0x11 );

		ESEDB_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		/* A database state of 2 (dirty shutdown) means the checksum is not checked
		 */
		byte_stream_copy_from_uint32_little_endian(
		 &( esedb_test_file_image_data[ 52 ] ),
		 2 );

		byte_stream_copy_from_uint32_little_endian(
		 &( esedb_test_file_image_data[ 4096 + 52 ] ),
		 2 );

		byte_stream_copy_from_uint32_little_endian(
		 &( esedb_test_file_image_data[ header_offset + header_value->offset ] ),
		 header_value->value );

		result = esedb_test_open_file_io_handle(
		          &file_io_handle,
		          esedb_test_file_image_data,
		          4096 * ESEDB_TEST_DATABASE_IMAGE_NUMBER_OF_PAGES,
		          &error );

		ESEDB_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libesedb_file_initialize(
		          &file,
		          &error );

		ESEDB_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libesedb_file_open_file_io_handle(
		          file,
		          file_io_handle,
		          LIBESEDB_OPEN_READ,
		          &error );

		ESEDB_TEST_ASSERT_EQUAL_INT(
		 header_value->description,
		 result,
		 header_value->expected_result );

		if( result == 1 )
		{
			result = libesedb_file_get_number_of_tables(
			          file,
			          &number_of_tables,
			          &error );

			ESEDB_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );
			ESEDB_TEST_ASSERT_EQUAL_INT(
			 "number_of_tables",
			 number_of_tables,
			 header_value->expected_number_of_tables );

			if( header_value->expected_number_of_tables == 0 )
			{
				/* A file without a catalog has no tables
				 */
				result = libesedb_file_get_table_by_utf8_name(
				          file,
				          (const uint8_t *) "Main",
				          4,
				          &table,
				          &error );

				ESEDB_TEST_ASSERT_EQUAL_INT(
				 "result",
				 result,
				 0 );
				ESEDB_TEST_ASSERT_IS_NULL(
				 "table",
				 table );

				result = libesedb_file_get_table_by_utf16_name(
				          file,
				          utf16_name,
				          4,
				          &table,
				          &error );

				ESEDB_TEST_ASSERT_EQUAL_INT(
				 "result",
				 result,
				 0 );
				ESEDB_TEST_ASSERT_IS_NULL(
				 "table",
				 table );
			}
		}
		else
		{
			ESEDB_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
		ESEDB_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		result = libesedb_file_free(
		          &file,
		          &error );

		ESEDB_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = esedb_test_close_file_io_handle(
		          &file_io_handle,
		          &error );

		ESEDB_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );
	}
	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( file != NULL )
	{
		libesedb_file_free(
		 &file,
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

/* Writes data to a file
 * Returns 1 if successful or 0 if not
 */
int esedb_test_file_image_write_file(
     const char *filename,
     const uint8_t *data,
     size_t data_size )
{
	FILE *file_stream  = NULL;
	size_t write_count = 0;

	file_stream = file_stream_open(
	               filename,
	               FILE_STREAM_BINARY_OPEN_WRITE );

	if( file_stream == NULL )
	{
		return( 0 );
	}
	write_count = file_stream_write(
	               file_stream,
	               data,
	               data_size );

	if( file_stream_close(
	     file_stream ) != 0 )
	{
		return( 0 );
	}
	return( write_count == data_size );
}

/* Tests checking the signature of and opening a database image by filename
 * Returns 1 if successful or 0 if not
 */
int esedb_test_file_image_open_filename(
     void )
{
	const char *filename     = "_esedb_test_file_image.edb";
	libcerror_error_t *error = NULL;
	libesedb_file_t *file    = NULL;
	int result               = 0;

#if defined( HAVE_WIDE_CHARACTER_TYPE )
	const wchar_t *wide_filename = L"_esedb_test_file_image.edb";
#endif
#if defined( HAVE_ESEDB_TEST_MEMORY )
	int attempt           = 0;
	int failure_triggered = 0;
#endif

	result = esedb_test_database_image_build(
	          esedb_test_file_image_data,
	          sizeof( esedb_test_file_image_data ),
	          4096,
	          0x11 );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* A file without the signature
	 */
	result = esedb_test_file_image_write_file(
	          filename,
	          (const uint8_t *) "not a database",
	          14 );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libesedb_check_file_signature(
	          filename,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );
	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = esedb_test_file_image_write_file(
	          filename,
	          esedb_test_file_image_data,
	          4096 * ESEDB_TEST_DATABASE_IMAGE_NUMBER_OF_PAGES );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libesedb_check_file_signature(
	          filename,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );
	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#if defined( HAVE_WIDE_CHARACTER_TYPE )
	result = libesedb_check_file_signature_wide(
	          wide_filename,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );
	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );
#endif
	result = libesedb_file_initialize(
	          &file,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libesedb_file_open(
	          file,
	          filename,
	          LIBESEDB_OPEN_READ,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libesedb_file_close(
	          file,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

#if defined( HAVE_ESEDB_TEST_MEMORY )

	/* Every failure of malloc must be reported
	 */
	for( attempt = 0;
	     attempt < 100000;
	     attempt++ )
	{
		esedb_test_malloc_attempts_before_fail = attempt;

		result = libesedb_check_file_signature(
		          filename,
		          &error );

		if( result == 1 )
		{
			result = libesedb_file_open(
			          file,
			          filename,
			          LIBESEDB_OPEN_READ,
			          &error );
		}
		failure_triggered                      = ( esedb_test_malloc_attempts_before_fail == -1 );
		esedb_test_malloc_attempts_before_fail = -1;

		if( result == 1 )
		{
			result = libesedb_file_close(
			          file,
			          &error );

			ESEDB_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 0 );
		}
		else
		{
			ESEDB_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );
			ESEDB_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );
		}
		if( error != NULL )
		{
			libcerror_error_free(
			 &error );
		}
		if( failure_triggered == 0 )
		{
			break;
		}
	}
	ESEDB_TEST_ASSERT_LESS_THAN_INT(
	 "attempt",
	 attempt,
	 100000 );

#endif /* defined( HAVE_ESEDB_TEST_MEMORY ) */

	result = libesedb_file_free(
	          &file,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = remove(
	          filename );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libesedb_check_file_signature(
	          filename,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	return( 1 );

on_error:
#if defined( HAVE_ESEDB_TEST_MEMORY )
	esedb_test_malloc_attempts_before_fail = -1;
#endif
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( file != NULL )
	{
		libesedb_file_free(
		 &file,
		 NULL );
	}
	remove(
	 filename );

	return( 0 );
}

/* Tests reading a table with a column of type NULL and with an 8 byte long value key
 * Returns 1 if successful or 0 if not
 */
int esedb_test_file_image_column_types(
     void )
{
	esedb_test_database_image_column_t columns[ 2 ] = {
		{ "Null", LIBESEDB_COLUMN_TYPE_NULL, 0, "ab", 2 },
		{ "LongValue", LIBESEDB_COLUMN_TYPE_LARGE_BINARY_DATA, 5, "\x01\x00\x00\x00\x00\x00\x00\x00", 8 } };

	uint8_t data[ 16 ];

	libbfio_handle_t *file_io_handle  = NULL;
	libcerror_error_t *error          = NULL;
	libesedb_file_t *file             = NULL;
	libesedb_long_value_t *long_value = NULL;
	libesedb_record_t *record         = NULL;
	libesedb_table_t *table           = NULL;
	uint64_t digest                   = 0;
	int result                        = 0;

	result = esedb_test_database_image_build_table(
	          esedb_test_file_image_data,
	          sizeof( esedb_test_file_image_data ),
	          "Types",
	          columns,
	          2,
	          (const uint8_t *) "eightkey",
	          8 );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = esedb_test_open_file_io_handle(
	          &file_io_handle,
	          esedb_test_file_image_data,
	          8192 * ESEDB_TEST_DATABASE_IMAGE_NUMBER_OF_PAGES,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libesedb_file_initialize(
	          &file,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libesedb_file_open_file_io_handle(
	          file,
	          file_io_handle,
	          LIBESEDB_OPEN_READ,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libesedb_file_get_table(
	          file,
	          0,
	          &table,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libesedb_table_get_record(
	          table,
	          0,
	          &record,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libesedb_record_get_value_data(
	          record,
	          0,
	          data,
	          2,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = memory_compare(
	          data,
	          "ab",
	          2 );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libesedb_record_get_long_value(
	          record,
	          1,
	          &long_value,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libesedb_long_value_get_data(
	          long_value,
	          data,
	          8,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = memory_compare(
	          data,
	          "eightkey",
	          8 );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libesedb_long_value_free(
	          &long_value,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libesedb_record_free(
	          &record,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libesedb_table_free(
	          &table,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libesedb_file_free(
	          &file,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = esedb_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* A column type that is not defined is not supported
	 */
	columns[ 0 ].type = 99;

	result = esedb_test_database_image_build_table(
	          esedb_test_file_image_data,
	          sizeof( esedb_test_file_image_data ),
	          "Types",
	          columns,
	          1,
	          NULL,
	          0 );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = esedb_test_file_image_read_data(
	          8192 * ESEDB_TEST_DATABASE_IMAGE_NUMBER_OF_PAGES,
	          -1,
	          NULL,
	          &digest );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( long_value != NULL )
	{
		libesedb_long_value_free(
		 &long_value,
		 NULL );
	}
	if( record != NULL )
	{
		libesedb_record_free(
		 &record,
		 NULL );
	}
	if( table != NULL )
	{
		libesedb_table_free(
		 &table,
		 NULL );
	}
	if( file != NULL )
	{
		libesedb_file_free(
		 &file,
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

#if defined( HAVE_ESEDB_TEST_MEMORY )

/* Tests that every failure of a memory function is reported
 * Returns 1 if successful or 0 if not
 */
int esedb_test_file_image_memory_failures(
     int *attempts_before_fail,
     int maximum_number_of_attempts )
{
	uint64_t digest          = 0;
	uint64_t expected_digest = 0;
	size_t data_size         = 4096 * ESEDB_TEST_DATABASE_IMAGE_NUMBER_OF_PAGES;
	int attempt              = 0;
	int failure_triggered    = 0;
	int result               = 0;

	result = esedb_test_database_image_build(
	          esedb_test_file_image_data,
	          sizeof( esedb_test_file_image_data ),
	          4096,
	          0x11 );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = esedb_test_file_image_read_data(
	          data_size,
	          -1,
	          NULL,
	          &expected_digest );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	for( attempt = 0;
	     attempt < maximum_number_of_attempts;
	     attempt++ )
	{
		*attempts_before_fail = attempt;

		result = esedb_test_file_image_read_data(
		          data_size,
		          -1,
		          NULL,
		          &digest );

		failure_triggered     = ( *attempts_before_fail == -1 );
		*attempts_before_fail = -1;

		if( failure_triggered == 0 )
		{
			break;
		}
		if( result == 1 )
		{
			ESEDB_TEST_ASSERT_EQUAL_UINT64(
			 "digest",
			 digest,
			 expected_digest );
		}
		else if( result != -1 )
		{
			/* Creating the file IO handle of the test itself failed
			 */
			ESEDB_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -2 );
		}
	}
	ESEDB_TEST_ASSERT_LESS_THAN_INT(
	 "attempt",
	 attempt,
	 maximum_number_of_attempts );

	return( 1 );

on_error:
	*attempts_before_fail = -1;

	return( 0 );
}

#endif /* defined( HAVE_ESEDB_TEST_MEMORY ) */

/* The main program
 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
int wmain(
     int argc ESEDB_TEST_ATTRIBUTE_UNUSED,
     wchar_t * const argv[] ESEDB_TEST_ATTRIBUTE_UNUSED )
#else
int main(
     int argc ESEDB_TEST_ATTRIBUTE_UNUSED,
     char * const argv[] ESEDB_TEST_ATTRIBUTE_UNUSED )
#endif
{
	int variant = 0;

	ESEDB_TEST_UNREFERENCED_PARAMETER( argc )
	ESEDB_TEST_UNREFERENCED_PARAMETER( argv )

	for( variant = 0;
	     variant < 4;
	     variant++ )
	{
		ESEDB_TEST_RUN_WITH_ARGS(
		 "libesedb_file_open values",
		 esedb_test_file_image_values,
		 variant );

		ESEDB_TEST_RUN_WITH_ARGS(
		 "libesedb_file_open IO failures",
		 esedb_test_file_image_io_failures,
		 variant );
	}
	ESEDB_TEST_RUN(
	 "public functions error cases",
	 esedb_test_file_image_error_cases );

#if defined( __GNUC__ ) && !defined( LIBESEDB_DLL_IMPORT )

	ESEDB_TEST_RUN(
	 "libesedb_record functions with missing internal values",
	 esedb_test_file_image_unreadable_record );

	ESEDB_TEST_RUN(
	 "libesedb_table functions with missing internal values",
	 esedb_test_file_image_unreadable_table );

	ESEDB_TEST_RUN(
	 "libesedb_column and libesedb_index functions with missing internal values",
	 esedb_test_file_image_unreadable_column_and_index );

	ESEDB_TEST_RUN(
	 "libesedb_long_value and libesedb_multi_value functions with missing internal values",
	 esedb_test_file_image_unreadable_long_and_multi_value );

	ESEDB_TEST_RUN(
	 "libesedb_file functions with missing internal values",
	 esedb_test_file_image_unreadable_file );

	ESEDB_TEST_RUN(
	 "libesedb_data_definition read functions with a location that does not match",
	 esedb_test_file_image_data_definition_locations );

#endif /* defined( __GNUC__ ) && !defined( LIBESEDB_DLL_IMPORT ) */

	ESEDB_TEST_RUN(
	 "libesedb_file_open damaged",
	 esedb_test_file_image_damaged );

	ESEDB_TEST_RUN(
	 "libesedb_file_open header values",
	 esedb_test_file_image_header_values_open );

	ESEDB_TEST_RUN(
	 "libesedb_file_open by filename",
	 esedb_test_file_image_open_filename );

	ESEDB_TEST_RUN(
	 "libesedb_record_get_value column types",
	 esedb_test_file_image_column_types );

	ESEDB_TEST_RUN(
	 "libesedb_file_open truncated",
	 esedb_test_file_image_truncated );

#if defined( HAVE_ESEDB_TEST_MEMORY )

	ESEDB_TEST_RUN_WITH_ARGS(
	 "libesedb_file_open malloc failures",
	 esedb_test_file_image_memory_failures,
	 &esedb_test_malloc_attempts_before_fail,
	 100000 );

	ESEDB_TEST_RUN_WITH_ARGS(
	 "libesedb_file_open memset failures",
	 esedb_test_file_image_memory_failures,
	 &esedb_test_memset_attempts_before_fail,
	 100000 );

	ESEDB_TEST_RUN_WITH_ARGS(
	 "libesedb_file_open memcpy failures",
	 esedb_test_file_image_memory_failures,
	 &esedb_test_memcpy_attempts_before_fail,
	 100000 );

	ESEDB_TEST_RUN_WITH_ARGS(
	 "libesedb_file_open realloc failures",
	 esedb_test_file_image_memory_failures,
	 &esedb_test_realloc_attempts_before_fail,
	 100000 );

#endif /* defined( HAVE_ESEDB_TEST_MEMORY ) */

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
