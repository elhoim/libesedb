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

#if !defined( _ESEDB_TEST_DATABASE_IMAGE_H )
#define _ESEDB_TEST_DATABASE_IMAGE_H

#include <common.h>
#include <types.h>

#if defined( __cplusplus )
extern "C" {
#endif

/* The image consists of the 2 file header pages and 24 database pages
 */
#define ESEDB_TEST_DATABASE_IMAGE_NUMBER_OF_PAGES	26

/* The maximum number of columns of a table built by esedb_test_database_image_build_table
 */
#define ESEDB_TEST_DATABASE_IMAGE_MAXIMUM_NUMBER_OF_COLUMNS	96

typedef struct esedb_test_database_image_column esedb_test_database_image_column_t;

struct esedb_test_database_image_column
{
	/* The column name
	 */
	const char *name;

	/* The column type
	 */
	uint32_t type;

	/* The value data flags
	 */
	uint8_t flags;

	/* The value data, where NULL represents no value
	 */
	const char *data;

	/* The value data size
	 */
	size_t data_size;
};

int esedb_test_database_image_build_table(
     uint8_t *image_data,
     size_t image_data_size,
     const char *table_name,
     const esedb_test_database_image_column_t *columns,
     int number_of_columns,
     const uint8_t *long_value_data,
     size_t long_value_data_size );

int esedb_test_database_image_build(
     uint8_t *image_data,
     size_t image_data_size,
     uint32_t page_size,
     uint32_t format_revision );

uint8_t *esedb_test_database_image_get_page(
          uint8_t *image_data,
          uint32_t page_size,
          uint32_t page_number );

#if defined( __cplusplus )
}
#endif

#endif /* !defined( _ESEDB_TEST_DATABASE_IMAGE_H ) */
