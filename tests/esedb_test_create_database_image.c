/*
 * Program that writes the synthetic database image used by the tools tests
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
#include <file_stream.h>
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "esedb_test_database_image.h"

uint8_t esedb_test_create_database_image_data[ 4096 * ESEDB_TEST_DATABASE_IMAGE_NUMBER_OF_PAGES ];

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
	FILE *file_stream  = NULL;
	size_t write_count = 0;

	if( argc != 2 )
	{
		fprintf(
		 stderr,
		 "Usage: esedb_test_create_database_image target\n" );

		return( EXIT_FAILURE );
	}
	if( esedb_test_database_image_build(
	     esedb_test_create_database_image_data,
	     sizeof( esedb_test_create_database_image_data ),
	     4096,
	     0x11 ) != 1 )
	{
		return( EXIT_FAILURE );
	}
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	file_stream = file_stream_open_wide(
	               argv[ 1 ],
	               _SYSTEM_STRING( FILE_STREAM_BINARY_OPEN_WRITE ) );
#else
	file_stream = file_stream_open(
	               argv[ 1 ],
	               FILE_STREAM_BINARY_OPEN_WRITE );
#endif
	if( file_stream == NULL )
	{
		return( EXIT_FAILURE );
	}
	write_count = file_stream_write(
	               file_stream,
	               esedb_test_create_database_image_data,
	               sizeof( esedb_test_create_database_image_data ) );

	if( file_stream_close(
	     file_stream ) != 0 )
	{
		return( EXIT_FAILURE );
	}
	if( write_count != sizeof( esedb_test_create_database_image_data ) )
	{
		return( EXIT_FAILURE );
	}
	return( EXIT_SUCCESS );
}
