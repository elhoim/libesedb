/*
 * Synthetic database image functions for testing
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
#include <memory.h>
#include <narrow_string.h>
#include <types.h>

#include "esedb_test_database_image.h"

/* The image contains:
 *
 * page 1        : database root
 * page 4 and 24 : catalog and backup catalog
 * page 5, 6, 10 : table "Main", a branch page with 2 leaf pages
 * page 7, 8, 16 : long values of table "Main", a branch page with 2 leaf pages
 * page 9, 11    : indexes "ById" and "ByIdAgain" of table "Main"
 * page 12, 13   : space tree of table "Main"
 * page 14       : table "Template"
 * page 15       : table "Derived", which uses table "Template"
 *
 * The records of table "Main" have the keys { 0x7f, 0x80, 0x00, 0x00, record number }
 */
typedef struct esedb_test_database_image esedb_test_database_image_t;

struct esedb_test_database_image
{
	/* The image data
	 */
	uint8_t *data;

	/* The page size
	 */
	uint32_t page_size;

	/* The format revision
	 */
	uint32_t format_revision;

	/* Value to indicate the extended page format is used
	 */
	int is_extended;
};

typedef struct esedb_test_database_image_value esedb_test_database_image_value_t;

struct esedb_test_database_image_value
{
	/* The data
	 */
	uint8_t data[ 4096 ];

	/* The data size
	 */
	size_t data_size;
};

typedef struct esedb_test_database_image_definition esedb_test_database_image_definition_t;

struct esedb_test_database_image_definition
{
	/* The table identifier
	 */
	uint32_t table_identifier;

	/* The type: 1 is a table, 2 a column, 3 an index, 4 long values and 5 a callback
	 */
	uint16_t type;

	/* The identifier
	 */
	uint32_t identifier;

	/* The number of the root page or the column type
	 */
	uint32_t page_number_or_column_type;

	/* The size
	 */
	uint32_t size;

	/* The codepage
	 */
	uint32_t codepage;

	/* The name
	 */
	const char *name;

	/* The name of the template table, where NULL represents no value
	 */
	const char *template_name;

	/* The default value, where NULL represents no value
	 */
	const char *default_value;
};

/* Retrieves the data of a specific database page
 */
uint8_t *esedb_test_database_image_get_page(
          uint8_t *image_data,
          uint32_t page_size,
          uint32_t page_number )
{
	return( &( image_data[ (size_t) ( page_number + 1 ) * page_size ] ) );
}

/* Appends data to a page value
 */
void esedb_test_database_image_append(
      esedb_test_database_image_value_t *value,
      const void *data,
      size_t data_size )
{
	if( ( data_size > 0 )
	 && ( data_size <= ( sizeof( value->data ) - value->data_size ) ) )
	{
		(void) memory_copy(
		        &( value->data[ value->data_size ] ),
		        data,
		        data_size );

		value->data_size += data_size;
	}
}

/* Appends a little-endian integer to a page value
 */
void esedb_test_database_image_append_integer(
      esedb_test_database_image_value_t *value,
      uint64_t integer_value,
      size_t integer_size )
{
	uint8_t byte_value = 0;

	while( integer_size > 0 )
	{
		byte_value = (uint8_t) ( integer_value & 0xff );

		esedb_test_database_image_append(
		 value,
		 &byte_value,
		 1 );

		integer_value >>= 8;
		integer_size   -= 1;
	}
}

/* Writes the header of a database page
 */
void esedb_test_database_image_write_page(
      esedb_test_database_image_t *image,
      uint32_t page_number,
      uint32_t flags,
      uint32_t previous_page_number,
      uint32_t next_page_number,
      uint32_t object_identifier )
{
	uint8_t *page_data = NULL;

	page_data = esedb_test_database_image_get_page(
	             image->data,
	             image->page_size,
	             page_number );

	byte_stream_copy_from_uint32_little_endian(
	 &( page_data[ 4 ] ),
	 page_number );

	byte_stream_copy_from_uint32_little_endian(
	 &( page_data[ 16 ] ),
	 previous_page_number );

	byte_stream_copy_from_uint32_little_endian(
	 &( page_data[ 20 ] ),
	 next_page_number );

	byte_stream_copy_from_uint32_little_endian(
	 &( page_data[ 24 ] ),
	 object_identifier );

	byte_stream_copy_from_uint32_little_endian(
	 &( page_data[ 36 ] ),
	 flags );
}

/* Adds a value to a database page
 */
void esedb_test_database_image_add_page_value(
      esedb_test_database_image_t *image,
      uint32_t page_number,
      uint8_t tag_flags,
      const uint8_t *data,
      size_t data_size )
{
	uint8_t *page_data      = NULL;
	size_t header_size      = 40;
	size_t tag_offset       = 0;
	size_t value_offset     = 0;
	uint16_t number_of_tags = 0;
	uint16_t previous_size  = 0;
	uint16_t previous_value = 0;
	uint16_t offset_mask    = 0x1fff;

	page_data = esedb_test_database_image_get_page(
	             image->data,
	             image->page_size,
	             page_number );

	if( image->is_extended != 0 )
	{
		header_size = 80;
		offset_mask = 0x7fff;
	}
	byte_stream_copy_to_uint16_little_endian(
	 &( page_data[ 34 ] ),
	 number_of_tags );

	if( number_of_tags > 0 )
	{
		tag_offset = image->page_size - ( (size_t) number_of_tags * 4 );

		byte_stream_copy_to_uint16_little_endian(
		 &( page_data[ tag_offset ] ),
		 previous_size );

		byte_stream_copy_to_uint16_little_endian(
		 &( page_data[ tag_offset + 2 ] ),
		 previous_value );

		value_offset = (size_t) ( previous_value & offset_mask ) + previous_size;
	}
	if( data_size > 0 )
	{
		(void) memory_copy(
		        &( page_data[ header_size + value_offset ] ),
		        data,
		        data_size );
	}
	tag_offset = image->page_size - ( (size_t) ( number_of_tags + 1 ) * 4 );

	byte_stream_copy_from_uint16_little_endian(
	 &( page_data[ tag_offset ] ),
	 (uint16_t) data_size );

	if( image->is_extended != 0 )
	{
		/* The page tag flags are stored in the upper bits of the value data
		 */
		if( tag_flags != 0 )
		{
			page_data[ header_size + value_offset + 1 ] |= (uint8_t) ( tag_flags << 5 );
		}
		byte_stream_copy_from_uint16_little_endian(
		 &( page_data[ tag_offset + 2 ] ),
		 (uint16_t) value_offset );
	}
	else
	{
		byte_stream_copy_from_uint16_little_endian(
		 &( page_data[ tag_offset + 2 ] ),
		 (uint16_t) ( value_offset | ( (uint16_t) tag_flags << 13 ) ) );
	}
	number_of_tags += 1;

	byte_stream_copy_from_uint16_little_endian(
	 &( page_data[ 34 ] ),
	 number_of_tags );
}

/* Adds the root page header to a database page
 */
void esedb_test_database_image_add_root_page_header(
      esedb_test_database_image_t *image,
      uint32_t page_number,
      uint32_t extent_space,
      uint32_t space_tree_page_number )
{
	esedb_test_database_image_value_t value;

	value.data_size = 0;

	esedb_test_database_image_append_integer(
	 &value,
	 1,
	 4 );

	esedb_test_database_image_append_integer(
	 &value,
	 0,
	 4 );

	esedb_test_database_image_append_integer(
	 &value,
	 extent_space,
	 4 );

	esedb_test_database_image_append_integer(
	 &value,
	 space_tree_page_number,
	 4 );

	esedb_test_database_image_add_page_value(
	 image,
	 page_number,
	 0,
	 value.data,
	 value.data_size );
}

/* Adds a keyed value to a database page
 * A common key size of 0 indicates no common key is used
 */
void esedb_test_database_image_add_keyed_value(
      esedb_test_database_image_t *image,
      uint32_t page_number,
      uint16_t common_key_size,
      const uint8_t *key,
      size_t key_size,
      const uint8_t *data,
      size_t data_size )
{
	esedb_test_database_image_value_t value;

	uint8_t tag_flags = 0;

	value.data_size = 0;

	if( common_key_size > 0 )
	{
		tag_flags = 0x04;

		esedb_test_database_image_append_integer(
		 &value,
		 common_key_size,
		 2 );
	}
	esedb_test_database_image_append_integer(
	 &value,
	 key_size,
	 2 );

	esedb_test_database_image_append(
	 &value,
	 key,
	 key_size );

	esedb_test_database_image_append(
	 &value,
	 data,
	 data_size );

	esedb_test_database_image_add_page_value(
	 image,
	 page_number,
	 tag_flags,
	 value.data,
	 value.data_size );
}

/* Adds a catalog definition to the catalog pages
 */
void esedb_test_database_image_add_definition(
      esedb_test_database_image_t *image,
      const esedb_test_database_image_definition_t *definition )
{
	esedb_test_database_image_value_t value;

	uint8_t key[ 4 ]            = { 0, 0, 0, 0 };
	size_t default_value_length = 0;
	size_t name_length          = 0;
	size_t template_name_length = 0;

	value.data_size = 0;

	name_length = narrow_string_length(
	               definition->name );

	if( definition->template_name != NULL )
	{
		template_name_length = narrow_string_length(
		                        definition->template_name );
	}
	if( definition->default_value != NULL )
	{
		default_value_length = narrow_string_length(
		                        definition->default_value );
	}
	/* The data definition header
	 */
	esedb_test_database_image_append_integer(
	 &value,
	 8,
	 1 );

	esedb_test_database_image_append_integer(
	 &value,
	 131,
	 1 );

	esedb_test_database_image_append_integer(
	 &value,
	 4 + 31,
	 2 );

	/* The fixed size data
	 */
	esedb_test_database_image_append_integer(
	 &value,
	 definition->table_identifier,
	 4 );

	esedb_test_database_image_append_integer(
	 &value,
	 definition->type,
	 2 );

	esedb_test_database_image_append_integer(
	 &value,
	 definition->identifier,
	 4 );

	esedb_test_database_image_append_integer(
	 &value,
	 definition->page_number_or_column_type,
	 4 );

	esedb_test_database_image_append_integer(
	 &value,
	 definition->size,
	 4 );

	esedb_test_database_image_append_integer(
	 &value,
	 0,
	 4 );

	esedb_test_database_image_append_integer(
	 &value,
	 definition->codepage,
	 4 );

	esedb_test_database_image_append_integer(
	 &value,
	 0,
	 5 );

	/* The variable size data: name, statistics, template table and default value
	 */
	esedb_test_database_image_append_integer(
	 &value,
	 name_length,
	 2 );

	esedb_test_database_image_append_integer(
	 &value,
	 0x8000 | name_length,
	 2 );

	if( template_name_length > 0 )
	{
		esedb_test_database_image_append_integer(
		 &value,
		 name_length + template_name_length,
		 2 );
	}
	else
	{
		esedb_test_database_image_append_integer(
		 &value,
		 0x8000 | name_length,
		 2 );
	}
	if( default_value_length > 0 )
	{
		esedb_test_database_image_append_integer(
		 &value,
		 name_length + template_name_length + default_value_length,
		 2 );
	}
	else
	{
		esedb_test_database_image_append_integer(
		 &value,
		 0x8000 | ( name_length + template_name_length ),
		 2 );
	}
	esedb_test_database_image_append(
	 &value,
	 definition->name,
	 name_length );

	esedb_test_database_image_append(
	 &value,
	 definition->template_name,
	 template_name_length );

	esedb_test_database_image_append(
	 &value,
	 definition->default_value,
	 default_value_length );

	byte_stream_copy_from_uint32_big_endian(
	 key,
	 definition->table_identifier );

	esedb_test_database_image_add_keyed_value(
	 image,
	 4,
	 0,
	 key,
	 4,
	 value.data,
	 value.data_size );

	esedb_test_database_image_add_keyed_value(
	 image,
	 24,
	 0,
	 key,
	 4,
	 value.data,
	 value.data_size );
}

/* Adds the catalog definitions
 */
void esedb_test_database_image_add_catalog(
      esedb_test_database_image_t *image )
{
	static const esedb_test_database_image_definition_t definitions[ 31 ] = {
		{ 10, 1, 10, 5, 0, 0, "Main", NULL, NULL },
		{ 10, 2, 1, 4, 4, 0, "Id", NULL, "1" },
		{ 10, 2, 2, 1, 1, 0, "Boolean", NULL, NULL },
		{ 10, 2, 3, 2, 1, 0, "Uint8", NULL, NULL },
		{ 10, 2, 4, 3, 2, 0, "Int16", NULL, NULL },
		{ 10, 2, 5, 17, 2, 0, "Uint16", NULL, NULL },
		{ 10, 2, 6, 14, 4, 0, "Uint32", NULL, NULL },
		{ 10, 2, 7, 15, 8, 0, "Int64", NULL, NULL },
		{ 10, 2, 8, 5, 8, 0, "Currency", NULL, NULL },
		{ 10, 2, 9, 8, 8, 0, "DateTime", NULL, NULL },
		{ 10, 2, 10, 6, 4, 0, "Float", NULL, NULL },
		{ 10, 2, 11, 7, 8, 0, "Double", NULL, NULL },
		{ 10, 2, 12, 16, 16, 0, "Guid", NULL, NULL },
		{ 10, 2, 128, 10, 255, 1252, "Text", NULL, NULL },
		{ 10, 2, 129, 10, 255, 1200, "UnicodeText", NULL, NULL },
		{ 10, 2, 130, 9, 255, 0, "Binary", NULL, NULL },
		{ 10, 2, 256, 12, 0, 0, "LargeText", NULL, NULL },
		{ 10, 2, 257, 11, 0, 0, "LargeBinary", NULL, NULL },
		{ 10, 2, 258, 10, 255, 1252, "MultiText", NULL, NULL },
		{ 10, 2, 259, 12, 0, 1252, "Compressed", NULL, NULL },
		{ 10, 2, 260, 12, 0, 1252, "LongText", NULL, NULL },
		{ 10, 4, 11, 7, 0, 0, "MainLongValues", NULL, NULL },
		{ 10, 3, 12, 9, 0, 0, "ById", NULL, NULL },
		{ 10, 3, 15, 11, 0, 0, "ByIdAgain", NULL, NULL },
		{ 10, 5, 13, 0, 0, 0, "Callback", NULL, NULL },
		{ 10, 9, 14, 0, 0, 0, "Unknown", NULL, NULL },
		{ 20, 1, 20, 14, 0, 0, "Template", NULL, NULL },
		{ 20, 2, 1, 4, 4, 0, "TemplateId", NULL, NULL },
		{ 20, 2, 128, 10, 255, 1252, "TemplateText", NULL, NULL },
		{ 21, 1, 21, 15, 0, 0, "Derived", "Template", NULL },
		{ 21, 2, 256, 12, 0, 1252, "DerivedText", NULL, NULL } };

	int definition_index = 0;

	for( definition_index = 0;
	     definition_index < 31;
	     definition_index++ )
	{
		esedb_test_database_image_add_definition(
		 image,
		 &( definitions[ definition_index ] ) );
	}
}

/* Appends tagged data type values to a record
 * The values consist of the identifier, value flags, value data size and value data
 */
void esedb_test_database_image_append_tagged_values(
      esedb_test_database_image_t *image,
      esedb_test_database_image_value_t *record,
      int number_of_values,
      const uint16_t *identifiers,
      const uint8_t *flags,
      const uint8_t **values_data,
      const size_t *values_data_size )
{
	size_t offset      = 0;
	int has_flags      = 0;
	int value_index    = 0;
	uint16_t value_tag = 0;

	/* Format revision 2 and earlier use the linear tagged data types format
	 */
	if( image->format_revision <= 2 )
	{
		for( value_index = 0;
		     value_index < number_of_values;
		     value_index++ )
		{
			has_flags = ( flags[ value_index ] != 0 );
			value_tag = (uint16_t) ( values_data_size[ value_index ] + has_flags );

			if( has_flags != 0 )
			{
				value_tag |= 0x8000;
			}
			esedb_test_database_image_append_integer(
			 record,
			 identifiers[ value_index ],
			 2 );

			esedb_test_database_image_append_integer(
			 record,
			 value_tag,
			 2 );

			if( has_flags != 0 )
			{
				esedb_test_database_image_append_integer(
				 record,
				 flags[ value_index ],
				 1 );
			}
			esedb_test_database_image_append(
			 record,
			 values_data[ value_index ],
			 values_data_size[ value_index ] );
		}
		return;
	}
	offset = (size_t) number_of_values * 4;

	for( value_index = 0;
	     value_index < number_of_values;
	     value_index++ )
	{
		has_flags = ( flags[ value_index ] != 0 ) || ( image->is_extended != 0 );
		value_tag = (uint16_t) offset;

		if( ( has_flags != 0 )
		 && ( image->is_extended == 0 ) )
		{
			value_tag |= 0x4000;
		}
		esedb_test_database_image_append_integer(
		 record,
		 identifiers[ value_index ],
		 2 );

		esedb_test_database_image_append_integer(
		 record,
		 value_tag,
		 2 );

		offset += values_data_size[ value_index ] + has_flags;
	}
	for( value_index = 0;
	     value_index < number_of_values;
	     value_index++ )
	{
		if( ( flags[ value_index ] != 0 )
		 || ( image->is_extended != 0 ) )
		{
			esedb_test_database_image_append_integer(
			 record,
			 flags[ value_index ],
			 1 );
		}
		esedb_test_database_image_append(
		 record,
		 values_data[ value_index ],
		 values_data_size[ value_index ] );
	}
}

/* Adds the records of table "Main"
 */
void esedb_test_database_image_add_main_records(
      esedb_test_database_image_t *image )
{
	/* "seven bits" in 7-bit compressed form
	 */
	static const uint8_t compressed_text[ 10 ] = { 0x10, 0xf3, 0xb2, 0xbd, 0xec, 0x06, 0x89, 0xd3, 0xf4, 0x39 };
	static const uint8_t guid[ 16 ]            = { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15 };
	static const uint8_t multi_value[ 9 ]      = { 0x04, 0x00, 0x06, 0x00, 'H', 'i', 'Y', 'o', 0 };
	static const uint8_t long_value_key1[ 4 ]  = { 1, 0, 0, 0 };
	static const uint8_t long_value_key2[ 4 ]  = { 2, 0, 0, 0 };
	static const uint16_t identifiers1[ 5 ]    = { 256, 257, 258, 259, 260 };
	static const uint8_t flags1[ 5 ]           = { 0, 0x05, 0x09, 0x02, 0x05 };
	static const size_t sizes1[ 5 ]            = { 3, 4, 8, 10, 4 };
	static const uint16_t identifiers3[ 2 ]    = { 256, 260 };
	static const uint8_t flags3[ 2 ]           = { 0, 0x05 };
	static const size_t sizes3[ 2 ]            = { 1, 4 };

	const uint8_t *values_data1[ 5 ] = { (const uint8_t *) "Tag", long_value_key2, multi_value, compressed_text, long_value_key1 };
	const uint8_t *values_data3[ 2 ] = { (const uint8_t *) "x", long_value_key1 };

	esedb_test_database_image_value_t record;

	uint8_t key[ 5 ] = { 0x7f, 0x80, 0x00, 0x00, 0x01 };

	/* Record 1 contains a value for every column
	 */
	record.data_size = 0;

	esedb_test_database_image_append_integer(
	 &record,
	 12,
	 1 );

	esedb_test_database_image_append_integer(
	 &record,
	 130,
	 1 );

	esedb_test_database_image_append_integer(
	 &record,
	 4 + 66,
	 2 );

	esedb_test_database_image_append_integer(
	 &record,
	 1,
	 4 );

	esedb_test_database_image_append_integer(
	 &record,
	 1,
	 1 );

	esedb_test_database_image_append_integer(
	 &record,
	 0x7f,
	 1 );

	esedb_test_database_image_append_integer(
	 &record,
	 0x1234,
	 2 );

	esedb_test_database_image_append_integer(
	 &record,
	 0x5678,
	 2 );

	esedb_test_database_image_append_integer(
	 &record,
	 0x55667788UL,
	 4 );

	esedb_test_database_image_append_integer(
	 &record,
	 (uint64_t) 0x0102030405060708ULL,
	 8 );

	esedb_test_database_image_append_integer(
	 &record,
	 (uint64_t) 0x1122334455667788ULL,
	 8 );

	esedb_test_database_image_append_integer(
	 &record,
	 (uint64_t) 0x01d0000000000000ULL,
	 8 );

	esedb_test_database_image_append_integer(
	 &record,
	 0x3fc00000UL,
	 4 );

	esedb_test_database_image_append_integer(
	 &record,
	 (uint64_t) 0x4004000000000000ULL,
	 8 );

	esedb_test_database_image_append(
	 &record,
	 guid,
	 16 );

	esedb_test_database_image_append_integer(
	 &record,
	 5,
	 2 );

	esedb_test_database_image_append_integer(
	 &record,
	 9,
	 2 );

	esedb_test_database_image_append_integer(
	 &record,
	 13,
	 2 );

	esedb_test_database_image_append(
	 &record,
	 "Hello",
	 5 );

	esedb_test_database_image_append(
	 &record,
	 "H\0i\0",
	 4 );

	esedb_test_database_image_append_integer(
	 &record,
	 0xefbeaddeUL,
	 4 );

	esedb_test_database_image_append_tagged_values(
	 image,
	 &record,
	 5,
	 identifiers1,
	 flags1,
	 values_data1,
	 sizes1 );

	esedb_test_database_image_add_keyed_value(
	 image,
	 6,
	 0,
	 key,
	 5,
	 record.data,
	 record.data_size );

	/* Record 2 only contains the identifier and uses a common key
	 */
	record.data_size = 0;

	esedb_test_database_image_append_integer(
	 &record,
	 1,
	 1 );

	esedb_test_database_image_append_integer(
	 &record,
	 127,
	 1 );

	esedb_test_database_image_append_integer(
	 &record,
	 8,
	 2 );

	esedb_test_database_image_append_integer(
	 &record,
	 2,
	 4 );

	key[ 4 ] = 2;

	esedb_test_database_image_add_keyed_value(
	 image,
	 6,
	 4,
	 &( key[ 4 ] ),
	 1,
	 record.data,
	 record.data_size );

	/* Record 3 is stored on the second leaf page
	 */
	record.data_size = 0;

	esedb_test_database_image_append_integer(
	 &record,
	 1,
	 1 );

	esedb_test_database_image_append_integer(
	 &record,
	 127,
	 1 );

	esedb_test_database_image_append_integer(
	 &record,
	 8,
	 2 );

	esedb_test_database_image_append_integer(
	 &record,
	 3,
	 4 );

	esedb_test_database_image_append_tagged_values(
	 image,
	 &record,
	 2,
	 identifiers3,
	 flags3,
	 values_data3,
	 sizes3 );

	key[ 4 ] = 3;

	esedb_test_database_image_add_keyed_value(
	 image,
	 10,
	 0,
	 key,
	 5,
	 record.data,
	 record.data_size );
}

/* Adds the long values of table "Main"
 */
void esedb_test_database_image_add_long_values(
      esedb_test_database_image_t *image )
{
	/* "abcdefghijklmnopqrstuvwxyz" in LZXPRESS compressed form
	 */
	static const uint8_t compressed_segment1[ 33 ] = {
		0x18, 0x1a, 0x00, 0x3f, 0x00, 0x00, 0x00, 'a', 'b', 'c', 'd', 'e', 'f', 'g', 'h', 'i',
		'j', 'k', 'l', 'm', 'n', 'o', 'p', 'q', 'r', 's', 't', 'u', 'v', 'w', 'x', 'y', 'z' };

	/* "0123456789" in LZXPRESS compressed form
	 */
	static const uint8_t compressed_segment2[ 17 ] = {
		0x18, 0x0a, 0x00, 0xff, 0xff, 0x3f, 0x00, '0', '1', '2', '3', '4', '5', '6', '7', '8', '9' };

	static const uint8_t header_data[ 8 ] = { 1, 0, 0, 0, 12, 0, 0, 0 };

	uint8_t key[ 8 ] = { 0, 0, 0, 1, 0, 0, 0, 0 };

	/* Long value 1 consists of the segments "Hello " and "world" including end-of-string
	 */
	esedb_test_database_image_add_keyed_value(
	 image,
	 8,
	 0,
	 key,
	 4,
	 header_data,
	 8 );

	esedb_test_database_image_add_keyed_value(
	 image,
	 8,
	 0,
	 key,
	 8,
	 (const uint8_t *) "Hello ",
	 6 );

	key[ 7 ] = 6;

	esedb_test_database_image_add_keyed_value(
	 image,
	 8,
	 0,
	 key,
	 8,
	 (const uint8_t *) "world",
	 6 );

	/* Long value 2 consists of 2 segments, which are compressed if the format supports it
	 */
	key[ 3 ] = 2;
	key[ 7 ] = 0;

	esedb_test_database_image_add_keyed_value(
	 image,
	 16,
	 0,
	 key,
	 4,
	 header_data,
	 8 );

	if( image->format_revision >= 0x11 )
	{
		esedb_test_database_image_add_keyed_value(
		 image,
		 16,
		 0,
		 key,
		 8,
		 compressed_segment1,
		 33 );

		key[ 7 ] = 26;

		esedb_test_database_image_add_keyed_value(
		 image,
		 16,
		 0,
		 key,
		 8,
		 compressed_segment2,
		 17 );
	}
	else
	{
		esedb_test_database_image_add_keyed_value(
		 image,
		 16,
		 0,
		 key,
		 8,
		 &( compressed_segment1[ 7 ] ),
		 26 );

		key[ 7 ] = 26;

		esedb_test_database_image_add_keyed_value(
		 image,
		 16,
		 0,
		 key,
		 8,
		 &( compressed_segment2[ 7 ] ),
		 10 );
	}
}

/* Writes the file headers, the database root page and the empty catalog pages
 */
void esedb_test_database_image_write_start(
      esedb_test_database_image_t *image )
{
	uint8_t key[ 4 ]     = { 0x7f, 0x80, 0x00, 0x00 };
	uint8_t *image_data  = NULL;
	uint32_t checksum    = 0x89abcdefUL;
	uint32_t value_32bit = 0;
	uint32_t page_number = 0;
	size_t data_offset   = 0;

	image_data = image->data;

	/* The file header and the backup file header
	 */
	byte_stream_copy_from_uint32_little_endian(
	 &( image_data[ 4 ] ),
	 0x89abcdefUL );

	byte_stream_copy_from_uint32_little_endian(
	 &( image_data[ 8 ] ),
	 0x620 );

	byte_stream_copy_from_uint32_little_endian(
	 &( image_data[ 52 ] ),
	 3 );

	byte_stream_copy_from_uint32_little_endian(
	 &( image_data[ 232 ] ),
	 image->format_revision );

	byte_stream_copy_from_uint32_little_endian(
	 &( image_data[ 236 ] ),
	 image->page_size );

	byte_stream_copy_from_uint32_little_endian(
	 &( image_data[ 340 ] ),
	 0x620 );

	byte_stream_copy_from_uint32_little_endian(
	 &( image_data[ 344 ] ),
	 image->format_revision );

	for( data_offset = 4;
	     data_offset < 668;
	     data_offset += 4 )
	{
		byte_stream_copy_to_uint32_little_endian(
		 &( image_data[ data_offset ] ),
		 value_32bit );

		checksum ^= value_32bit;
	}
	byte_stream_copy_from_uint32_little_endian(
	 image_data,
	 checksum );

	(void) memory_copy(
	        &( image_data[ image->page_size ] ),
	        image_data,
	        668 );

	/* The database root page
	 */
	esedb_test_database_image_write_page(
	 image,
	 1,
	 0x03,
	 0,
	 0,
	 1 );

	esedb_test_database_image_add_root_page_header(
	 image,
	 1,
	 0,
	 0 );

	esedb_test_database_image_add_keyed_value(
	 image,
	 1,
	 0,
	 key,
	 4,
	 key,
	 4 );

	/* The catalog and backup catalog pages
	 */
	for( page_number = 4;
	     page_number <= 24;
	     page_number += 20 )
	{
		esedb_test_database_image_write_page(
		 image,
		 page_number,
		 0x03,
		 0,
		 0,
		 2 );

		esedb_test_database_image_add_root_page_header(
		 image,
		 page_number,
		 0,
		 0 );
	}
}

/* Builds the database image
 * The page size must be 4096 or larger
 * Returns 1 if successful or -1 on error
 */
int esedb_test_database_image_build(
     uint8_t *image_data,
     size_t image_data_size,
     uint32_t page_size,
     uint32_t format_revision )
{
	esedb_test_database_image_t image;
	esedb_test_database_image_value_t value;

	static const uint8_t long_value_branch_key[ 8 ] = { 0, 0, 0, 1, 0, 0, 0, 6 };

	uint8_t key[ 5 ]     = { 0x7f, 0x80, 0x00, 0x00, 0x01 };
	uint32_t page_number = 0;
	int record_number    = 0;

	if( ( image_data == NULL )
	 || ( page_size < 4096 )
	 || ( image_data_size < ( (size_t) page_size * ESEDB_TEST_DATABASE_IMAGE_NUMBER_OF_PAGES ) ) )
	{
		return( -1 );
	}
	if( memory_set(
	     image_data,
	     0,
	     image_data_size ) == NULL )
	{
		return( -1 );
	}
	image.data            = image_data;
	image.page_size       = page_size;
	image.format_revision = format_revision;
	image.is_extended     = ( format_revision >= 0x11 ) && ( page_size >= 16384 );

	esedb_test_database_image_write_start(
	 &image );

	esedb_test_database_image_add_catalog(
	 &image );

	/* The root page of table "Main", the last branch value has an empty key
	 */
	esedb_test_database_image_write_page(
	 &image,
	 5,
	 0x05,
	 0,
	 0,
	 10 );

	esedb_test_database_image_add_root_page_header(
	 &image,
	 5,
	 1,
	 12 );

	value.data_size = 0;
	key[ 4 ]        = 2;

	esedb_test_database_image_append_integer(
	 &value,
	 6,
	 4 );

	esedb_test_database_image_add_keyed_value(
	 &image,
	 5,
	 0,
	 key,
	 5,
	 value.data,
	 4 );

	value.data_size = 0;

	esedb_test_database_image_append_integer(
	 &value,
	 10,
	 4 );

	esedb_test_database_image_add_keyed_value(
	 &image,
	 5,
	 0,
	 key,
	 0,
	 value.data,
	 4 );

	/* The leaf pages of table "Main", the first value contains the common key
	 */
	esedb_test_database_image_write_page(
	 &image,
	 6,
	 0x02,
	 0,
	 10,
	 10 );

	esedb_test_database_image_add_page_value(
	 &image,
	 6,
	 0,
	 key,
	 4 );

	esedb_test_database_image_write_page(
	 &image,
	 10,
	 0x02,
	 6,
	 0,
	 10 );

	esedb_test_database_image_add_page_value(
	 &image,
	 10,
	 0,
	 key,
	 0 );

	esedb_test_database_image_add_main_records(
	 &image );

	/* The long values pages of table "Main"
	 */
	esedb_test_database_image_write_page(
	 &image,
	 7,
	 0x85,
	 0,
	 0,
	 11 );

	esedb_test_database_image_add_root_page_header(
	 &image,
	 7,
	 0,
	 0 );

	/* The first branch value has the key of the last segment of long value 1
	 */
	value.data_size = 0;

	esedb_test_database_image_append_integer(
	 &value,
	 8,
	 4 );

	esedb_test_database_image_add_keyed_value(
	 &image,
	 7,
	 0,
	 long_value_branch_key,
	 8,
	 value.data,
	 4 );

	value.data_size = 0;

	esedb_test_database_image_append_integer(
	 &value,
	 16,
	 4 );

	esedb_test_database_image_add_keyed_value(
	 &image,
	 7,
	 0,
	 key,
	 0,
	 value.data,
	 4 );

	esedb_test_database_image_write_page(
	 &image,
	 8,
	 0x82,
	 0,
	 16,
	 11 );

	esedb_test_database_image_add_page_value(
	 &image,
	 8,
	 0,
	 key,
	 0 );

	esedb_test_database_image_write_page(
	 &image,
	 16,
	 0x82,
	 8,
	 0,
	 11 );

	esedb_test_database_image_add_page_value(
	 &image,
	 16,
	 0,
	 key,
	 0 );

	esedb_test_database_image_add_long_values(
	 &image );

	/* The index pages, the values contain the record keys in reverse order
	 */
	for( page_number = 9;
	     page_number <= 11;
	     page_number += 2 )
	{
		esedb_test_database_image_write_page(
		 &image,
		 page_number,
		 0x43,
		 0,
		 0,
		 page_number + 3 );

		esedb_test_database_image_add_root_page_header(
		 &image,
		 page_number,
		 0,
		 0 );

		for( record_number = 3;
		     record_number >= 1;
		     record_number-- )
		{
			key[ 4 ] = (uint8_t) record_number;

			esedb_test_database_image_add_keyed_value(
			 &image,
			 page_number,
			 0,
			 &( key[ 4 ] ),
			 1,
			 key,
			 5 );
		}
	}
	/* The space tree pages: owned pages and available pages
	 */
	for( page_number = 12;
	     page_number <= 13;
	     page_number++ )
	{
		esedb_test_database_image_write_page(
		 &image,
		 page_number,
		 0x23,
		 0,
		 0,
		 10 );

		esedb_test_database_image_add_root_page_header(
		 &image,
		 page_number,
		 0,
		 0 );

		value.data_size = 0;
		key[ 0 ]        = 0;
		key[ 1 ]        = 0;
		key[ 2 ]        = 0;
		key[ 3 ]        = 10;

		esedb_test_database_image_append_integer(
		 &value,
		 2,
		 4 );

		esedb_test_database_image_add_keyed_value(
		 &image,
		 page_number,
		 0,
		 key,
		 4,
		 value.data,
		 4 );
	}
	/* The tables "Template" and "Derived"
	 */
	key[ 0 ] = 0x7f;
	key[ 1 ] = 0x80;
	key[ 3 ] = 0;
	key[ 4 ] = 1;

	for( page_number = 14;
	     page_number <= 15;
	     page_number++ )
	{
		esedb_test_database_image_write_page(
		 &image,
		 page_number,
		 0x03,
		 0,
		 0,
		 page_number + 6 );

		esedb_test_database_image_add_root_page_header(
		 &image,
		 page_number,
		 0,
		 0 );

		value.data_size = 0;

		esedb_test_database_image_append_integer(
		 &value,
		 1,
		 1 );

		esedb_test_database_image_append_integer(
		 &value,
		 128,
		 1 );

		esedb_test_database_image_append_integer(
		 &value,
		 8,
		 2 );

		esedb_test_database_image_append_integer(
		 &value,
		 page_number,
		 4 );

		esedb_test_database_image_append_integer(
		 &value,
		 4,
		 2 );

		esedb_test_database_image_append(
		 &value,
		 "Base",
		 4 );

		if( page_number == 15 )
		{
			static const uint16_t identifier = 256;
			static const uint8_t flags       = 0;
			static const size_t size         = 7;

			const uint8_t *data = (const uint8_t *) "Derived";

			esedb_test_database_image_append_tagged_values(
			 &image,
			 &value,
			 1,
			 &identifier,
			 &flags,
			 &data,
			 &size );
		}
		esedb_test_database_image_add_keyed_value(
		 &image,
		 page_number,
		 0,
		 key,
		 5,
		 value.data,
		 value.data_size );
	}
	return( 1 );
}

/* Builds a database image with a single table that contains a single record
 * The image uses 8192 byte pages. All columns are tagged data types, starting with identifier 256.
 * A long value column refers to long value 1, which has a single segment with the long value data.
 * Returns 1 if successful or -1 on error
 */
int esedb_test_database_image_build_table(
     uint8_t *image_data,
     size_t image_data_size,
     const char *table_name,
     const esedb_test_database_image_column_t *columns,
     int number_of_columns,
     const uint8_t *long_value_data,
     size_t long_value_data_size )
{
	esedb_test_database_image_t image;
	esedb_test_database_image_definition_t definition;
	esedb_test_database_image_value_t record;

	const uint8_t *values_data[ ESEDB_TEST_DATABASE_IMAGE_MAXIMUM_NUMBER_OF_COLUMNS ];
	size_t values_data_size[ ESEDB_TEST_DATABASE_IMAGE_MAXIMUM_NUMBER_OF_COLUMNS ];
	uint16_t identifiers[ ESEDB_TEST_DATABASE_IMAGE_MAXIMUM_NUMBER_OF_COLUMNS ];
	uint8_t flags[ ESEDB_TEST_DATABASE_IMAGE_MAXIMUM_NUMBER_OF_COLUMNS ];

	static const uint8_t header_data[ 8 ] = { 1, 0, 0, 0, 0, 0, 0, 0 };

	uint8_t key[ 5 ]             = { 0x7f, 0x80, 0x00, 0x00, 0x01 };
	uint8_t long_value_key[ 12 ] = { 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0 };
	size_t long_value_key_size   = 4;
	int column_index             = 0;
	int number_of_values         = 0;

	if( ( image_data == NULL )
	 || ( number_of_columns > ESEDB_TEST_DATABASE_IMAGE_MAXIMUM_NUMBER_OF_COLUMNS )
	 || ( image_data_size < ( (size_t) 8192 * ESEDB_TEST_DATABASE_IMAGE_NUMBER_OF_PAGES ) ) )
	{
		return( -1 );
	}
	if( memory_set(
	     image_data,
	     0,
	     image_data_size ) == NULL )
	{
		return( -1 );
	}
	image.data            = image_data;
	image.page_size       = 8192;
	image.format_revision = 0x11;
	image.is_extended     = 0;

	esedb_test_database_image_write_start(
	 &image );

	definition.table_identifier           = 10;
	definition.type                       = 1;
	definition.identifier                 = 10;
	definition.page_number_or_column_type = 5;
	definition.size                       = 0;
	definition.codepage                   = 0;
	definition.name                       = table_name;
	definition.template_name              = NULL;
	definition.default_value              = NULL;

	esedb_test_database_image_add_definition(
	 &image,
	 &definition );

	record.data_size = 0;

	esedb_test_database_image_append_integer(
	 &record,
	 0,
	 1 );

	esedb_test_database_image_append_integer(
	 &record,
	 127,
	 1 );

	esedb_test_database_image_append_integer(
	 &record,
	 4,
	 2 );

	for( column_index = 0;
	     column_index < number_of_columns;
	     column_index++ )
	{
		definition.type                       = 2;
		definition.identifier                 = (uint32_t) ( 256 + column_index );
		definition.page_number_or_column_type = columns[ column_index ].type;
		definition.codepage                   = 0;
		definition.name                       = columns[ column_index ].name;

		if( ( columns[ column_index ].type == 10 )
		 || ( columns[ column_index ].type == 12 ) )
		{
			definition.codepage = 1252;
		}
		esedb_test_database_image_add_definition(
		 &image,
		 &definition );

		if( columns[ column_index ].data != NULL )
		{
			identifiers[ number_of_values ]      = (uint16_t) ( 256 + column_index );
			flags[ number_of_values ]            = columns[ column_index ].flags;
			values_data[ number_of_values ]      = (const uint8_t *) columns[ column_index ].data;
			values_data_size[ number_of_values ] = columns[ column_index ].data_size;

			number_of_values++;
		}
		/* A long value key is either 4 or 8 bytes of size
		 */
		if( ( ( columns[ column_index ].flags & 0x04 ) != 0 )
		 && ( columns[ column_index ].data_size == 8 ) )
		{
			long_value_key[ 3 ] = 0;
			long_value_key[ 7 ] = 1;
			long_value_key_size = 8;
		}
	}
	esedb_test_database_image_append_tagged_values(
	 &image,
	 &record,
	 number_of_values,
	 identifiers,
	 flags,
	 values_data,
	 values_data_size );

	esedb_test_database_image_write_page(
	 &image,
	 5,
	 0x03,
	 0,
	 0,
	 10 );

	esedb_test_database_image_add_root_page_header(
	 &image,
	 5,
	 0,
	 0 );

	esedb_test_database_image_add_keyed_value(
	 &image,
	 5,
	 0,
	 key,
	 5,
	 record.data,
	 record.data_size );

	if( long_value_data != NULL )
	{
		definition.type                       = 4;
		definition.identifier                 = 11;
		definition.page_number_or_column_type = 7;
		definition.codepage                   = 0;
		definition.name                       = "LongValues";

		esedb_test_database_image_add_definition(
		 &image,
		 &definition );

		esedb_test_database_image_write_page(
		 &image,
		 7,
		 0x83,
		 0,
		 0,
		 11 );

		esedb_test_database_image_add_root_page_header(
		 &image,
		 7,
		 0,
		 0 );

		esedb_test_database_image_add_keyed_value(
		 &image,
		 7,
		 0,
		 long_value_key,
		 long_value_key_size,
		 header_data,
		 8 );

		/* A long value of size 0 has no segments
		 */
		if( long_value_data_size > 0 )
		{
			esedb_test_database_image_add_keyed_value(
			 &image,
			 7,
			 0,
			 long_value_key,
			 long_value_key_size + 4,
			 long_value_data,
			 long_value_data_size );
		}
	}
	return( 1 );
}
