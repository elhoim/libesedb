/*
 * Tools export_handle type test program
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
#include <memory.h>
#include <narrow_string.h>
#include <system_string.h>
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#if defined( HAVE_UNISTD_H )
#include <unistd.h>
#endif

#include "esedb_test_database_image.h"
#include "esedb_test_function_hooks.h"
#include "esedb_test_functions.h"
#include "esedb_test_libbfio.h"
#include "esedb_test_libcdata.h"
#include "esedb_test_libcerror.h"
#include "esedb_test_libclocale.h"
#include "esedb_test_libcnotify.h"
#include "esedb_test_libesedb.h"
#include "esedb_test_libfcache.h"
#include "esedb_test_libfdata.h"
#include "esedb_test_macros.h"
#include "esedb_test_memory.h"
#include "esedb_test_record_image.h"
#include "esedb_test_unused.h"

#include "../libesedb/libesedb_catalog_definition.h"
#include "../libesedb/libesedb_data_definition.h"
#include "../libesedb/libesedb_definitions.h"
#include "../libesedb/libesedb_index.h"
#include "../libesedb/libesedb_io_handle.h"
#include "../libesedb/libesedb_long_value.h"
#include "../libesedb/libesedb_page_tree.h"
#include "../libesedb/libesedb_record.h"
#include "../libesedb/libesedb_table.h"
#include "../libesedb/libesedb_table_definition.h"

#include "../esedbtools/database_types.h"
#include "../esedbtools/esedbtools_libcfile.h"
#include "../esedbtools/esedbtools_libcpath.h"
#include "../esedbtools/exchange.h"
#include "../esedbtools/export.h"
#include "../esedbtools/export_handle.h"
#include "../esedbtools/srumdb.h"
#include "../esedbtools/webcache.h"
#include "../esedbtools/windows_search.h"
#include "../esedbtools/windows_security.h"

#if !defined( LIBESEDB_HAVE_BFIO )

LIBESEDB_EXTERN \
int libesedb_file_open_file_io_handle(
     libesedb_file_t *file,
     libbfio_handle_t *file_io_handle,
     int access_flags,
     libesedb_error_t **error );

#endif /* !defined( LIBESEDB_HAVE_BFIO ) */

/* Tests the export_handle_initialize function
 * Returns 1 if successful or 0 if not
 */
int esedb_test_tools_export_handle_initialize(
     void )
{
	export_handle_t *export_handle  = NULL;
	libcerror_error_t *error        = NULL;
	int result                      = 0;

#if defined( HAVE_ESEDB_TEST_MEMORY )
	int number_of_malloc_fail_tests = 1;
	int number_of_memset_fail_tests = 1;
	int test_number                 = 0;
#endif

	/* Test regular cases
	 */
	result = export_handle_initialize(
	          &export_handle,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "export_handle",
	 export_handle );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_free(
	          &export_handle,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "export_handle",
	 export_handle );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = export_handle_initialize(
	          NULL,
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

	export_handle = (export_handle_t *) 0x12345678UL;

	result = export_handle_initialize(
	          &export_handle,
	          &error );

	export_handle = NULL;

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#if defined( HAVE_ESEDB_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test export_handle_initialize with malloc failing
		 */
		esedb_test_malloc_attempts_before_fail = test_number;

		result = export_handle_initialize(
		          &export_handle,
		          &error );

		if( esedb_test_malloc_attempts_before_fail != -1 )
		{
			esedb_test_malloc_attempts_before_fail = -1;

			if( export_handle != NULL )
			{
				export_handle_free(
				 &export_handle,
				 NULL );
			}
		}
		else
		{
			ESEDB_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			ESEDB_TEST_ASSERT_IS_NULL(
			 "export_handle",
			 export_handle );

			ESEDB_TEST_ASSERT_IS_NOT_NULL(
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
		/* Test export_handle_initialize with memset failing
		 */
		esedb_test_memset_attempts_before_fail = test_number;

		result = export_handle_initialize(
		          &export_handle,
		          &error );

		if( esedb_test_memset_attempts_before_fail != -1 )
		{
			esedb_test_memset_attempts_before_fail = -1;

			if( export_handle != NULL )
			{
				export_handle_free(
				 &export_handle,
				 NULL );
			}
		}
		else
		{
			ESEDB_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			ESEDB_TEST_ASSERT_IS_NULL(
			 "export_handle",
			 export_handle );

			ESEDB_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( HAVE_ESEDB_TEST_MEMORY ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( export_handle != NULL )
	{
		export_handle_free(
		 &export_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the export_handle_free function
 * Returns 1 if successful or 0 if not
 */
int esedb_test_tools_export_handle_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = export_handle_free(
	          NULL,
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
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the export_handle_signal_abort function
 * Returns 1 if successful or 0 if not
 */
int esedb_test_tools_export_handle_signal_abort(
     void )
{
	export_handle_t *export_handle = NULL;
	libcerror_error_t *error       = NULL;
	int result                     = 0;

	/* Test error cases
	 */
	result = export_handle_signal_abort(
	          NULL,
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

	result = export_handle_initialize(
	          &export_handle,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "export_handle",
	 export_handle );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular case
	 */
	result = export_handle_signal_abort(
	          export_handle,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "abort",
	 export_handle->abort,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Clean up
	 */
	result = export_handle_free(
	          &export_handle,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "export_handle",
	 export_handle );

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
	if( export_handle != NULL )
	{
		export_handle_free(
		 &export_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the export_handle_set_export_mode function
 * Returns 1 if successful or 0 if not
 */
int esedb_test_tools_export_handle_set_export_mode(
     void )
{
	export_handle_t *export_handle = NULL;
	libcerror_error_t *error       = NULL;
	int result                     = 0;

	/* Test error cases
	 */
	result = export_handle_set_export_mode(
	          NULL,
	          _SYSTEM_STRING( "all" ),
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

	result = export_handle_initialize(
	          &export_handle,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "export_handle",
	 export_handle );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_set_export_mode(
	          export_handle,
	          NULL,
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

	/* Test regular cases
	 */
	result = export_handle_set_export_mode(
	          export_handle,
	          _SYSTEM_STRING( "all" ),
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "export_mode",
	 (int) export_handle->export_mode,
	 EXPORT_MODE_ALL );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_set_export_mode(
	          export_handle,
	          _SYSTEM_STRING( "tables" ),
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "export_mode",
	 (int) export_handle->export_mode,
	 EXPORT_MODE_TABLES );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test case with an unsupported export mode
	 */
	result = export_handle_set_export_mode(
	          export_handle,
	          _SYSTEM_STRING( "unsupported" ),
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Clean up
	 */
	result = export_handle_free(
	          &export_handle,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "export_handle",
	 export_handle );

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
	if( export_handle != NULL )
	{
		export_handle_free(
		 &export_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the export_handle_set_ascii_codepage function
 * Returns 1 if successful or 0 if not
 */
int esedb_test_tools_export_handle_set_ascii_codepage(
     void )
{
	export_handle_t *export_handle = NULL;
	libcerror_error_t *error       = NULL;
	int result                     = 0;

	/* Test error cases
	 */
	result = export_handle_set_ascii_codepage(
	          NULL,
	          _SYSTEM_STRING( "ascii" ),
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

	result = export_handle_initialize(
	          &export_handle,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "export_handle",
	 export_handle );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular case
	 */
	result = export_handle_set_ascii_codepage(
	          export_handle,
	          _SYSTEM_STRING( "ascii" ),
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "ascii_codepage",
	 export_handle->ascii_codepage,
	 LIBCLOCALE_CODEPAGE_ASCII );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test case with an unsupported codepage string
	 */
	result = export_handle_set_ascii_codepage(
	          export_handle,
	          _SYSTEM_STRING( "unsupported" ),
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "ascii_codepage",
	 export_handle->ascii_codepage,
	 LIBESEDB_CODEPAGE_WINDOWS_1252 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Clean up
	 */
	result = export_handle_free(
	          &export_handle,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "export_handle",
	 export_handle );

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
	if( export_handle != NULL )
	{
		export_handle_free(
		 &export_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the export_handle_set_target_path function
 * Returns 1 if successful or 0 if not
 */
int esedb_test_tools_export_handle_set_target_path(
     void )
{
	export_handle_t *export_handle  = NULL;
	libcerror_error_t *error        = NULL;
	int result                      = 0;

#if defined( HAVE_ESEDB_TEST_MEMORY )
	int number_of_malloc_fail_tests = 1;
	int test_number                 = 0;
#endif

	/* Test error cases
	 */
	result = export_handle_set_target_path(
	          NULL,
	          _SYSTEM_STRING( "." ),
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

	result = export_handle_initialize(
	          &export_handle,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "export_handle",
	 export_handle );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_set_target_path(
	          export_handle,
	          NULL,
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

	/* Test regular case
	 */
	result = export_handle_set_target_path(
	          export_handle,
	          _SYSTEM_STRING( "." ),
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "target_path",
	 export_handle->target_path );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test overwriting existing target path
	 */
	result = export_handle_set_target_path(
	          export_handle,
	          _SYSTEM_STRING( "test_target" ),
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "target_path",
	 export_handle->target_path );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#if defined( HAVE_ESEDB_TEST_MEMORY )
	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		esedb_test_malloc_attempts_before_fail = test_number;

		result = export_handle_set_target_path(
		          export_handle,
		          _SYSTEM_STRING( "test_target2" ),
		          &error );

		if( esedb_test_malloc_attempts_before_fail != -1 )
		{
			esedb_test_malloc_attempts_before_fail = -1;

			if( error != NULL )
			{
				libcerror_error_free(
				 &error );
			}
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

			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( HAVE_ESEDB_TEST_MEMORY ) */

	/* Clean up
	 */
	result = export_handle_free(
	          &export_handle,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "export_handle",
	 export_handle );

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
	if( export_handle != NULL )
	{
		export_handle_free(
		 &export_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the export_handle_set_export_path function
 * Returns 1 if successful or 0 if not
 */
int esedb_test_tools_export_handle_set_export_path(
     void )
{
	export_handle_t *export_handle  = NULL;
	libcerror_error_t *error        = NULL;
	system_character_t *export_path = NULL;
	size_t export_path_size         = 0;
	int result                      = 0;

	/* Test error cases
	 */
	result = export_handle_set_export_path(
	          NULL,
	          _SYSTEM_STRING( "." ),
	          1,
	          _SYSTEM_STRING( ".export" ),
	          7,
	          &export_path,
	          &export_path_size,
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

	result = export_handle_initialize(
	          &export_handle,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "export_handle",
	 export_handle );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_set_export_path(
	          export_handle,
	          NULL,
	          1,
	          _SYSTEM_STRING( ".export" ),
	          7,
	          &export_path,
	          &export_path_size,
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

	result = export_handle_set_export_path(
	          export_handle,
	          _SYSTEM_STRING( "." ),
	          1,
	          NULL,
	          7,
	          &export_path,
	          &export_path_size,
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

	result = export_handle_set_export_path(
	          export_handle,
	          _SYSTEM_STRING( "." ),
	          1,
	          _SYSTEM_STRING( ".export" ),
	          7,
	          NULL,
	          &export_path_size,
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

	result = export_handle_set_export_path(
	          export_handle,
	          _SYSTEM_STRING( "." ),
	          1,
	          _SYSTEM_STRING( ".export" ),
	          7,
	          &export_path,
	          NULL,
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

	/* Test regular case
	 */
	result = export_handle_set_export_path(
	          export_handle,
	          _SYSTEM_STRING( "." ),
	          1,
	          _SYSTEM_STRING( ".export" ),
	          7,
	          &export_path,
	          &export_path_size,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "export_path",
	 export_path );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test overwriting an existing export path
	 */
	result = export_handle_set_export_path(
	          export_handle,
	          _SYSTEM_STRING( "test" ),
	          4,
	          _SYSTEM_STRING( ".export" ),
	          7,
	          &export_path,
	          &export_path_size,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "export_path",
	 export_path );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	memory_free(
	 export_path );

	export_path      = NULL;
	export_path_size = 0;

	/* Clean up
	 */
	result = export_handle_free(
	          &export_handle,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "export_handle",
	 export_handle );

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
	if( export_path != NULL )
	{
		memory_free(
		 export_path );
	}
	if( export_handle != NULL )
	{
		export_handle_free(
		 &export_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the export_handle_create_items_export_path function
 * Returns 1 if successful or 0 if not
 */
int esedb_test_tools_export_handle_create_items_export_path(
     void )
{
	export_handle_t *export_handle = NULL;
	libcerror_error_t *error       = NULL;
	int result                     = 0;

	/* Test error cases
	 */
	result = export_handle_create_items_export_path(
	          NULL,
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

	result = export_handle_initialize(
	          &export_handle,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "export_handle",
	 export_handle );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error case: no target path set
	 */
	result = export_handle_create_items_export_path(
	          export_handle,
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

	/* Clean up
	 */
	result = export_handle_free(
	          &export_handle,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "export_handle",
	 export_handle );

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
	if( export_handle != NULL )
	{
		export_handle_free(
		 &export_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the export_handle_open and export_handle_close functions
 * Returns 1 if successful or 0 if not
 */
int esedb_test_tools_export_handle_open_close(
     void )
{
	export_handle_t *export_handle = NULL;
	libcerror_error_t *error       = NULL;
	int result                     = 0;

	/* Test error cases
	 */
	result = export_handle_open(
	          NULL,
	          _SYSTEM_STRING( "nonexistent" ),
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

	result = export_handle_close(
	          NULL,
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

	result = export_handle_initialize(
	          &export_handle,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "export_handle",
	 export_handle );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error case: open a file that does not exist
	 */
	result = export_handle_open(
	          export_handle,
	          _SYSTEM_STRING( "nonexistent" ),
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

	/* Test error case: close a file that was not opened
	 */
	result = export_handle_close(
	          export_handle,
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

	/* Clean up
	 */
	result = export_handle_free(
	          &export_handle,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "export_handle",
	 export_handle );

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
	if( export_handle != NULL )
	{
		export_handle_free(
		 &export_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the export_handle_create_item_filename function
 * Returns 1 if successful or 0 if not
 */
int esedb_test_tools_export_handle_create_item_filename(
     void )
{
	export_handle_t *export_handle    = NULL;
	libcerror_error_t *error          = NULL;
	system_character_t *item_filename = NULL;
	size_t item_filename_size         = 0;
	int result                        = 0;

	/* Test error cases
	 */
	result = export_handle_create_item_filename(
	          NULL,
	          0,
	          _SYSTEM_STRING( "item" ),
	          4,
	          &item_filename,
	          &item_filename_size,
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

	result = export_handle_initialize(
	          &export_handle,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "export_handle",
	 export_handle );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_create_item_filename(
	          export_handle,
	          0,
	          NULL,
	          4,
	          &item_filename,
	          &item_filename_size,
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

	result = export_handle_create_item_filename(
	          export_handle,
	          0,
	          _SYSTEM_STRING( "item" ),
	          4,
	          NULL,
	          &item_filename_size,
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

	result = export_handle_create_item_filename(
	          export_handle,
	          0,
	          _SYSTEM_STRING( "item" ),
	          4,
	          &item_filename,
	          NULL,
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

	/* Clean up
	 */
	result = export_handle_free(
	          &export_handle,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "export_handle",
	 export_handle );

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
	if( item_filename != NULL )
	{
		memory_free(
		 item_filename );
	}
	if( export_handle != NULL )
	{
		export_handle_free(
		 &export_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the export_handle_create_text_item_file function
 * Returns 1 if successful or 0 if not
 */
int esedb_test_tools_export_handle_create_text_item_file(
     void )
{
	FILE *item_file_stream         = NULL;
	export_handle_t *export_handle = NULL;
	libcerror_error_t *error       = NULL;
	int result                     = 0;

	/* Test error cases
	 */
	result = export_handle_create_text_item_file(
	          NULL,
	          _SYSTEM_STRING( "item.txt" ),
	          8,
	          _SYSTEM_STRING( "." ),
	          1,
	          &item_file_stream,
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

	result = export_handle_initialize(
	          &export_handle,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "export_handle",
	 export_handle );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_create_text_item_file(
	          export_handle,
	          _SYSTEM_STRING( "item.txt" ),
	          8,
	          _SYSTEM_STRING( "." ),
	          1,
	          NULL,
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

	/* Clean up
	 */
	result = export_handle_free(
	          &export_handle,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "export_handle",
	 export_handle );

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
	if( item_file_stream != NULL )
	{
		fclose(
		 item_file_stream );
	}
	if( export_handle != NULL )
	{
		export_handle_free(
		 &export_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the export_handle_export_table function
 * Returns 1 if successful or 0 if not
 */
int esedb_test_tools_export_handle_export_table(
     void )
{
	export_handle_t *export_handle = NULL;
	libcerror_error_t *error       = NULL;
	int result                     = 0;

	/* Test error cases
	 */
	result = export_handle_export_table(
	          NULL,
	          0,
	          NULL,
	          0,
	          _SYSTEM_STRING( "table" ),
	          5,
	          _SYSTEM_STRING( "." ),
	          1,
	          NULL,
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

	result = export_handle_initialize(
	          &export_handle,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "export_handle",
	 export_handle );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_export_table(
	          export_handle,
	          0,
	          NULL,
	          0,
	          _SYSTEM_STRING( "table" ),
	          5,
	          _SYSTEM_STRING( "." ),
	          1,
	          NULL,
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

	/* Clean up
	 */
	result = export_handle_free(
	          &export_handle,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "export_handle",
	 export_handle );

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
	if( export_handle != NULL )
	{
		export_handle_free(
		 &export_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the export_handle_export_indexes function
 * Returns 1 if successful or 0 if not
 */
int esedb_test_tools_export_handle_export_indexes(
     void )
{
	export_handle_t *export_handle = NULL;
	libcerror_error_t *error       = NULL;
	int result                     = 0;

	/* Test error cases
	 */
	result = export_handle_export_indexes(
	          NULL,
	          NULL,
	          _SYSTEM_STRING( "table" ),
	          5,
	          _SYSTEM_STRING( "." ),
	          1,
	          NULL,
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

	result = export_handle_initialize(
	          &export_handle,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "export_handle",
	 export_handle );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_export_indexes(
	          export_handle,
	          NULL,
	          _SYSTEM_STRING( "table" ),
	          5,
	          _SYSTEM_STRING( "." ),
	          1,
	          NULL,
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

	/* Clean up
	 */
	result = export_handle_free(
	          &export_handle,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "export_handle",
	 export_handle );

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
	if( export_handle != NULL )
	{
		export_handle_free(
		 &export_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the export_handle_export_index function
 * Returns 1 if successful or 0 if not
 */
int esedb_test_tools_export_handle_export_index(
     void )
{
	export_handle_t *export_handle = NULL;
	libcerror_error_t *error       = NULL;
	int result                     = 0;

	/* Test error cases
	 */
	result = export_handle_export_index(
	          NULL,
	          NULL,
	          0,
	          _SYSTEM_STRING( "index" ),
	          5,
	          _SYSTEM_STRING( "." ),
	          1,
	          NULL,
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

	result = export_handle_initialize(
	          &export_handle,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "export_handle",
	 export_handle );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_export_index(
	          export_handle,
	          NULL,
	          0,
	          _SYSTEM_STRING( "index" ),
	          5,
	          _SYSTEM_STRING( "." ),
	          1,
	          NULL,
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

	/* Clean up
	 */
	result = export_handle_free(
	          &export_handle,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "export_handle",
	 export_handle );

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
	if( export_handle != NULL )
	{
		export_handle_free(
		 &export_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the export_handle_export_record functions
 * Returns 1 if successful or 0 if not
 */
int esedb_test_tools_export_handle_export_record(
     void )
{
#if defined( __GNUC__ ) && !defined( LIBESEDB_DLL_IMPORT )
	uint8_t image_data[ 16384 ];
#endif

	libcerror_error_t *error                      = NULL;
	int result                                    = 0;

#if defined( __GNUC__ ) && !defined( LIBESEDB_DLL_IMPORT )
	FILE *record_file_stream                      = NULL;
	libbfio_handle_t *file_io_handle              = NULL;
	libesedb_catalog_definition_t *col17_def      = NULL;
	libesedb_catalog_definition_t *col18_def      = NULL;
	libesedb_data_definition_t *data_definition   = NULL;
	libesedb_io_handle_t *io_handle               = NULL;
	libesedb_long_value_t *long_value             = NULL;
	libesedb_page_tree_t *long_values_page_tree   = NULL;
	libesedb_page_tree_t *table_page_tree         = NULL;
	libesedb_record_t *record                     = NULL;
	libesedb_table_definition_t *table_definition = NULL;
	libfcache_cache_t *pages_cache                = NULL;
	libfdata_vector_t *pages_vector               = NULL;
	uint8_t *long_value_data                      = NULL;
	size_t long_value_data_size                   = 0;
	int segment_index                             = 0;
	int value_entry                               = 0;

#if defined( HAVE_ESEDB_TEST_MEMORY )
	int number_of_malloc_fail_tests               = 2;
	int test_number                               = 0;
#endif
#endif /* defined( __GNUC__ ) && !defined( LIBESEDB_DLL_IMPORT ) */

	/* Test error cases
	 */
	result = export_handle_export_record(
	          NULL,
	          NULL,
	          NULL,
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

	result = export_handle_export_record_value(
	          NULL,
	          0,
	          NULL,
	          NULL,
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

	result = export_handle_export_basic_record_value(
	          NULL,
	          0,
	          NULL,
	          NULL,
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

	result = export_handle_export_long_record_value(
	          NULL,
	          0,
	          NULL,
	          NULL,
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

#if defined( __GNUC__ ) && !defined( LIBESEDB_DLL_IMPORT )

	/* Build synthetic record and test regular and error paths
	 */
	if( esedb_test_record_build_image(
	     image_data ) == 0 )
	{
		goto on_error;
	}
	result = libesedb_io_handle_initialize(
	          &io_handle,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	io_handle->format_version  = 0x00000620;
	io_handle->format_revision = 0x0000000c;
	io_handle->page_size       = 4096;

	result = libesedb_io_handle_set_pages_data_range(
	          io_handle,
	          16384,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = esedb_test_open_file_io_handle(
	          &file_io_handle,
	          image_data,
	          16384,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfdata_vector_initialize(
	          &pages_vector,
	          (size64_t) io_handle->page_size,
	          (intptr_t *) io_handle,
	          NULL,
	          NULL,
	          (int (*)(intptr_t *, intptr_t *, libfdata_vector_t *, libfdata_cache_t *, int, int, off64_t, size64_t, uint32_t, uint8_t, libcerror_error_t **)) &libesedb_io_handle_read_page,
	          NULL,
	          LIBFDATA_DATA_HANDLE_FLAG_NON_MANAGED,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfdata_vector_append_segment(
	          pages_vector,
	          &segment_index,
	          0,
	          io_handle->pages_data_offset,
	          io_handle->pages_data_size,
	          0,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfcache_cache_initialize(
	          &pages_cache,
	          4,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = esedb_test_record_build_table_definition(
	          &table_definition,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libesedb_page_tree_initialize(
	          &table_page_tree,
	          io_handle,
	          pages_vector,
	          pages_cache,
	          2,
	          1,
	          table_definition,
	          NULL,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libesedb_page_tree_initialize(
	          &long_values_page_tree,
	          io_handle,
	          pages_vector,
	          pages_cache,
	          4,
	          2,
	          table_definition,
	          NULL,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libesedb_page_tree_get_leaf_value_by_index(
	          table_page_tree,
	          file_io_handle,
	          0,
	          &data_definition,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libesedb_record_initialize(
	          &record,
	          file_io_handle,
	          io_handle,
	          table_definition,
	          NULL,
	          pages_vector,
	          pages_cache,
	          pages_vector,
	          pages_cache,
	          data_definition,
	          long_values_page_tree,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	record_file_stream = tmpfile();

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "record_file_stream",
	 record_file_stream );

	/* Test export_handle_export_record (all 20 columns including long & multi values)
	 */
	result = export_handle_export_record(
	          record,
	          record_file_stream,
	          NULL,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = export_handle_export_record(
	          record,
	          NULL,
	          NULL,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test export_handle_export_record_value and basic_record_value error cases
	 */
	result = export_handle_export_record_value(
	          record,
	          0,
	          NULL,
	          NULL,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = export_handle_export_record_value(
	          record,
	          -1,
	          record_file_stream,
	          NULL,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = export_handle_export_basic_record_value(
	          record,
	          0,
	          NULL,
	          NULL,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = export_handle_export_basic_record_value(
	          record,
	          -1,
	          record_file_stream,
	          NULL,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	for( value_entry = 0;
	     value_entry < 17;
	     value_entry++ )
	{
		result = export_handle_export_basic_record_value(
		          record,
		          value_entry,
		          record_file_stream,
		          NULL,
		          &error );

		ESEDB_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );
	}
	/* Test export_handle_export_long_record_value (binary, text, non-long-value error, NULL stream)
	 */
	result = export_handle_export_long_record_value(
	          record,
	          17,
	          record_file_stream,
	          NULL,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libesedb_table_definition_get_column_catalog_definition_by_index(
	          table_definition,
	          17,
	          &col17_def,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	col17_def->column_type = LIBESEDB_COLUMN_TYPE_LARGE_TEXT;
	col17_def->codepage    = LIBESEDB_CODEPAGE_WINDOWS_1252;

	result = export_handle_export_long_record_value(
	          record,
	          17,
	          record_file_stream,
	          NULL,
	          &error );

	col17_def->column_type = LIBESEDB_COLUMN_TYPE_LARGE_BINARY_DATA;
	col17_def->codepage    = 0;

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = export_handle_export_long_record_value(
	          record,
	          14,
	          record_file_stream,
	          NULL,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = export_handle_export_long_record_value(
	          record,
	          17,
	          NULL,
	          NULL,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = export_handle_export_long_record_value(
	          record,
	          -1,
	          record_file_stream,
	          NULL,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test export_handle_export_record_value with unknown column type (col 14 as 99)
	 */
	result = libesedb_table_definition_get_column_catalog_definition_by_index(
	          table_definition,
	          14,
	          &col18_def,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	col18_def->column_type = 99;

	result = export_handle_export_record_value(
	          record,
	          14,
	          record_file_stream,
	          NULL,
	          &error );

	col18_def->column_type = LIBESEDB_COLUMN_TYPE_BINARY_DATA;

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test export_handle_export_record_value with binary multi-value (col 18 as BINARY_DATA)
	 */
	result = libesedb_table_definition_get_column_catalog_definition_by_index(
	          table_definition,
	          18,
	          &col18_def,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	col18_def->column_type = LIBESEDB_COLUMN_TYPE_BINARY_DATA;

	result = export_handle_export_record_value(
	          record,
	          18,
	          record_file_stream,
	          NULL,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

#if defined( HAVE_ESEDB_TEST_MEMORY )
	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		esedb_test_malloc_attempts_before_fail = test_number;

		result = export_handle_export_record_value(
		          record,
		          18,
		          record_file_stream,
		          NULL,
		          &error );

		if( esedb_test_malloc_attempts_before_fail != -1 )
		{
			esedb_test_malloc_attempts_before_fail = -1;

			if( error != NULL )
			{
				libcerror_error_free(
				 &error );
			}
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

			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( HAVE_ESEDB_TEST_MEMORY ) */

	col18_def->column_type = LIBESEDB_COLUMN_TYPE_TEXT;

	/* Test export_handle_export_basic_record_value with non-basic flags (col 17 LONG_VALUE)
	 */
	result = export_handle_export_basic_record_value(
	          record,
	          17,
	          record_file_stream,
	          NULL,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test export_filetime, export_floatingtime, and export_get_compressed_long_value_data
	 */
	result = export_filetime(
	          NULL,
	          0,
	          _BYTE_STREAM_ENDIAN_LITTLE,
	          record_file_stream,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = export_filetime(
	          record,
	          6,
	          _BYTE_STREAM_ENDIAN_LITTLE,
	          NULL,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = export_filetime(
	          record,
	          0,
	          _BYTE_STREAM_ENDIAN_LITTLE,
	          record_file_stream,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = export_filetime(
	          record,
	          14,
	          _BYTE_STREAM_ENDIAN_LITTLE,
	          record_file_stream,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = export_filetime(
	          record,
	          6,
	          _BYTE_STREAM_ENDIAN_LITTLE,
	          record_file_stream,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = export_floatingtime(
	          NULL,
	          0,
	          _BYTE_STREAM_ENDIAN_LITTLE,
	          record_file_stream,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = export_floatingtime(
	          record,
	          8,
	          _BYTE_STREAM_ENDIAN_LITTLE,
	          NULL,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = export_floatingtime(
	          record,
	          0,
	          _BYTE_STREAM_ENDIAN_LITTLE,
	          record_file_stream,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = export_floatingtime(
	          record,
	          8,
	          _BYTE_STREAM_ENDIAN_LITTLE,
	          record_file_stream,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = export_get_compressed_long_value_data(
	          NULL,
	          &long_value_data,
	          &long_value_data_size,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libesedb_record_get_long_value(
	          record,
	          17,
	          &long_value,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = export_get_compressed_long_value_data(
	          long_value,
	          NULL,
	          &long_value_data_size,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = export_get_compressed_long_value_data(
	          long_value,
	          &long_value_data,
	          NULL,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = export_get_compressed_long_value_data(
	          long_value,
	          &long_value_data,
	          &long_value_data_size,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = export_get_compressed_long_value_data(
	          long_value,
	          &long_value_data,
	          &long_value_data_size,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	memory_free(
	 long_value_data );

	long_value_data = NULL;

#if defined( HAVE_ESEDB_TEST_MEMORY )
	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		esedb_test_malloc_attempts_before_fail = test_number;

		result = export_get_compressed_long_value_data(
		          long_value,
		          &long_value_data,
		          &long_value_data_size,
		          &error );

		if( esedb_test_malloc_attempts_before_fail != -1 )
		{
			esedb_test_malloc_attempts_before_fail = -1;

			if( long_value_data != NULL )
			{
				memory_free(
				 long_value_data );

				long_value_data = NULL;
			}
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

			libcerror_error_free(
			 &error );
		}
	}
	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		esedb_test_malloc_attempts_before_fail = test_number;

		result = export_filetime(
		          record,
		          6,
		          _BYTE_STREAM_ENDIAN_LITTLE,
		          record_file_stream,
		          &error );

		if( esedb_test_malloc_attempts_before_fail != -1 )
		{
			esedb_test_malloc_attempts_before_fail = -1;

			if( error != NULL )
			{
				libcerror_error_free(
				 &error );
			}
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

			libcerror_error_free(
			 &error );
		}
	}
	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		esedb_test_malloc_attempts_before_fail = test_number;

		result = export_floatingtime(
		          record,
		          8,
		          _BYTE_STREAM_ENDIAN_LITTLE,
		          record_file_stream,
		          &error );

		if( esedb_test_malloc_attempts_before_fail != -1 )
		{
			esedb_test_malloc_attempts_before_fail = -1;

			if( error != NULL )
			{
				libcerror_error_free(
				 &error );
			}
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

			libcerror_error_free(
			 &error );
		}
	}
	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		esedb_test_malloc_attempts_before_fail = test_number;

		result = export_handle_export_basic_record_value(
		          record,
		          12,
		          record_file_stream,
		          NULL,
		          &error );

		if( esedb_test_malloc_attempts_before_fail != -1 )
		{
			esedb_test_malloc_attempts_before_fail = -1;

			if( error != NULL )
			{
				libcerror_error_free(
				 &error );
			}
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

			libcerror_error_free(
			 &error );
		}
	}
	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		esedb_test_malloc_attempts_before_fail = test_number;

		result = export_handle_export_basic_record_value(
		          record,
		          8,
		          record_file_stream,
		          NULL,
		          &error );

		if( esedb_test_malloc_attempts_before_fail != -1 )
		{
			esedb_test_malloc_attempts_before_fail = -1;

			if( error != NULL )
			{
				libcerror_error_free(
				 &error );
			}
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

			libcerror_error_free(
			 &error );
		}
	}
	for( test_number = 0;
	     test_number < 6;
	     test_number++ )
	{
		esedb_test_malloc_attempts_before_fail = test_number;

		result = export_handle_export_long_record_value(
		          record,
		          17,
		          record_file_stream,
		          NULL,
		          &error );

		if( esedb_test_malloc_attempts_before_fail != -1 )
		{
			esedb_test_malloc_attempts_before_fail = -1;

			if( error != NULL )
			{
				libcerror_error_free(
				 &error );
			}
		}
		else if( result == -1 )
		{
			ESEDB_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
		else
		{
			ESEDB_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 0 );
		}
	}
	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		esedb_test_malloc_attempts_before_fail = test_number;

		result = export_handle_export_record_value(
		          record,
		          12,
		          record_file_stream,
		          NULL,
		          &error );

		if( esedb_test_malloc_attempts_before_fail != -1 )
		{
			esedb_test_malloc_attempts_before_fail = -1;

			if( error != NULL )
			{
				libcerror_error_free(
				 &error );
			}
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

			libcerror_error_free(
			 &error );
		}
	}
	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		esedb_test_malloc_attempts_before_fail = test_number;

		result = export_handle_export_record_value(
		          record,
		          14,
		          record_file_stream,
		          NULL,
		          &error );

		if( esedb_test_malloc_attempts_before_fail != -1 )
		{
			esedb_test_malloc_attempts_before_fail = -1;

			if( error != NULL )
			{
				libcerror_error_free(
				 &error );
			}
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

			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( HAVE_ESEDB_TEST_MEMORY ) */

	result = libesedb_long_value_free(
	          &long_value,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Clean up
	 */
	if( fclose(
	     record_file_stream ) != 0 )
	{
		goto on_error;
	}
	record_file_stream = NULL;

	result = libesedb_record_free(
	          &record,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libesedb_page_tree_free(
	          &long_values_page_tree,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libesedb_page_tree_free(
	          &table_page_tree,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libesedb_table_definition_free(
	          &table_definition,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfcache_cache_free(
	          &pages_cache,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfdata_vector_free(
	          &pages_vector,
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

	result = libesedb_io_handle_free(
	          &io_handle,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

#endif /* defined( __GNUC__ ) && !defined( LIBESEDB_DLL_IMPORT ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
#if defined( __GNUC__ ) && !defined( LIBESEDB_DLL_IMPORT )
	if( long_value_data != NULL )
	{
		memory_free(
		 long_value_data );
	}
	if( long_value != NULL )
	{
		libesedb_long_value_free(
		 &long_value,
		 NULL );
	}
	if( record_file_stream != NULL )
	{
		fclose(
		 record_file_stream );
	}
	if( record != NULL )
	{
		libesedb_record_free(
		 &record,
		 NULL );
	}
	if( long_values_page_tree != NULL )
	{
		libesedb_page_tree_free(
		 &long_values_page_tree,
		 NULL );
	}
	if( table_page_tree != NULL )
	{
		libesedb_page_tree_free(
		 &table_page_tree,
		 NULL );
	}
	if( table_definition != NULL )
	{
		libesedb_table_definition_free(
		 &table_definition,
		 NULL );
	}
	if( pages_cache != NULL )
	{
		libfcache_cache_free(
		 &pages_cache,
		 NULL );
	}
	if( pages_vector != NULL )
	{
		libfdata_vector_free(
		 &pages_vector,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	if( io_handle != NULL )
	{
		libesedb_io_handle_free(
		 &io_handle,
		 NULL );
	}
#endif /* defined( __GNUC__ ) && !defined( LIBESEDB_DLL_IMPORT ) */

	return( 0 );
}

/* Tests the export_handle_export_file function
 * Returns 1 if successful or 0 if not
 */
int esedb_test_tools_export_handle_export_file(
     void )
{
	export_handle_t *export_handle = NULL;
	libcerror_error_t *error       = NULL;
	int result                     = 0;

	/* Test error cases
	 */
	result = export_handle_export_file(
	          NULL,
	          _SYSTEM_STRING( "table" ),
	          5,
	          NULL,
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

	result = export_handle_initialize(
	          &export_handle,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = export_handle_export_file(
	          export_handle,
	          _SYSTEM_STRING( "table" ),
	          (size_t) SSIZE_MAX + 1,
	          NULL,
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

	/* Test empty file (0 tables)
	 */
	result = export_handle_export_file(
	          export_handle,
	          NULL,
	          0,
	          NULL,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_free(
	          &export_handle,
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
	if( export_handle != NULL )
	{
		export_handle_free(
		 &export_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the export_handle_free_table_name function
 * Returns 1 if successful or 0 if not
 */
int esedb_test_tools_export_handle_free_table_name(
     void )
{
	char *table_name         = NULL;
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = export_handle_free_table_name(
	          NULL,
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

	/* Test regular cases
	 */
	result = export_handle_free_table_name(
	          &table_name,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "table_name",
	 table_name );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	table_name = (char *) memory_allocate( 6 );

	if( table_name == NULL )
	{
		goto on_error;
	}
	if( memory_copy(
	     table_name,
	     "table",
	     6 ) == NULL )
	{
		goto on_error;
	}
	result = export_handle_free_table_name(
	          &table_name,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "table_name",
	 table_name );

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
	if( table_name != NULL )
	{
		memory_free(
		 table_name );
	}
	return( 0 );
}

#if defined( __GNUC__ ) && !defined( LIBESEDB_DLL_IMPORT )

uint8_t esedb_test_tools_export_handle_database_image[ 4096 * ESEDB_TEST_DATABASE_IMAGE_NUMBER_OF_PAGES ];

/* Exports the database image
 * Returns the result of export_handle_export_file, -2 if the file could not be opened
 * or -3 if the export failed without an error
 */
int esedb_test_tools_export_handle_export_image(
     export_handle_t *export_handle,
     libbfio_handle_t *file_io_handle,
     const system_character_t *table_name,
     size_t table_name_length )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	if( libesedb_file_open_file_io_handle(
	     export_handle->input_file,
	     file_io_handle,
	     LIBESEDB_OPEN_READ,
	     &error ) != 1 )
	{
		result = -2;
	}
	else
	{
		result = export_handle_export_file(
		          export_handle,
		          table_name,
		          table_name_length,
		          NULL,
		          &error );

		if( ( result == -1 )
		 && ( error == NULL ) )
		{
			result = -3;
		}
		libesedb_file_close(
		 export_handle->input_file,
		 NULL );
	}
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( result );
}

static const char * const esedb_test_tools_export_handle_export_directories[] = {
	"_esedb_test_table.export",
	"_esedb_test_image.export/Main",
	"_esedb_test_image.export/Template",
	"_esedb_test_image.export/Derived",
	"_esedb_test_image.export",
	"_esedb_test_export/indexes",
	"_esedb_test_export/indexes_fail",
	"_esedb_test_export/table_fail",
	"_esedb_test_export"
};

static const char * const esedb_test_tools_export_handle_export_files[] = {
	"_esedb_test_table.export/Msg.0",
	"_esedb_test_table.export/Global.0",
	"_esedb_test_table.export/Folders.0",
	"_esedb_test_table.export/Mailbox.0",
	"_esedb_test_table.export/PerUserRead.0",
	"_esedb_test_table.export/SystemIndex_0A.0",
	"_esedb_test_table.export/SystemIndex_Gthr.0",
	"_esedb_test_table.export/SmTblSection.0",
	"_esedb_test_table.export/SmTblVersion.0",
	"_esedb_test_table.export/Containers.0",
	"_esedb_test_table.export/Container_1.0",
	"_esedb_test_table.export/{D10CA2FE-6FCF-4F6D-848E-B2E99266FA86}.0",
	"_esedb_test_table.export/Generic.0",
	"_esedb_test_image.export/Main.0",
	"_esedb_test_image.export/Template.1",
	"_esedb_test_image.export/Derived.2",
	"_esedb_test_image.export/ByIdAgain.1",
	"_esedb_test_image.export/Main/ByIdAgain.1",
	"_esedb_test_export/table.0",
	"_esedb_test_export/Msg.0",
	"_esedb_test_export/Global.0",
	"_esedb_test_export/Folders.0",
	"_esedb_test_export/Mailbox.0",
	"_esedb_test_export/PerUserRead.0",
	"_esedb_test_export/{01234567-89ab-cdef-0123-456789abcdef}.0",
	"_esedb_test_export/Containers.0",
	"_esedb_test_export/Container_1.0",
	"_esedb_test_export/SystemIndex_0A.0",
	"_esedb_test_export/SystemIndex_Gthr.0",
	"_esedb_test_export/SmTblSection.0",
	"_esedb_test_export/SmTblVersion.0",
	"_esedb_test_export/indexes.0",
	"_esedb_test_export/index.0",
	"_esedb_test_export/index_fail.0",
	"_esedb_test_export/table_fail.0",
	"_esedb_test_export/aborted.0"
};

/* Cleans up the test export directory and files
 */
void esedb_test_tools_export_handle_cleanup_export_directory(
      void )
{
	size_t entry_index           = 0;
	size_t number_of_directories = 0;
	size_t number_of_files       = 0;

	/* Remove exported files and directories
	 */
	number_of_files = sizeof( esedb_test_tools_export_handle_export_files ) / sizeof( const char * );

	for( entry_index = 0;
	     entry_index < number_of_files;
	     entry_index++ )
	{
		remove(
		 esedb_test_tools_export_handle_export_files[ entry_index ] );
	}
	number_of_directories = sizeof( esedb_test_tools_export_handle_export_directories ) / sizeof( const char * );

	for( entry_index = 0;
	     entry_index < number_of_directories;
	     entry_index++ )
	{
#if defined( WINAPI )
		RemoveDirectoryA(
		 (LPCSTR) esedb_test_tools_export_handle_export_directories[ entry_index ] );
#elif defined( HAVE_UNISTD_H )
		rmdir(
		 esedb_test_tools_export_handle_export_directories[ entry_index ] );
#endif
	}
}

#if defined( HAVE_ESEDB_TEST_MEMORY )

/* Tests that the export handles every failure of a memory function
 * Returns 1 if successful or 0 if not
 */
int esedb_test_tools_export_handle_export_image_memory_failures(
     export_handle_t *export_handle,
     libbfio_handle_t *file_io_handle,
     int *attempts_before_fail )
{
	int attempt           = 0;
	int failure_triggered = 0;
	int result            = 0;

	for( attempt = 0;
	     attempt < 100000;
	     attempt++ )
	{
		esedb_test_tools_export_handle_cleanup_export_directory();

		*attempts_before_fail = attempt;

		result = esedb_test_tools_export_handle_export_image(
		          export_handle,
		          file_io_handle,
		          NULL,
		          0 );

		failure_triggered     = ( *attempts_before_fail == -1 );
		*attempts_before_fail = -1;

		if( failure_triggered == 0 )
		{
			break;
		}
		ESEDB_TEST_ASSERT_NOT_EQUAL_INT(
		 "result",
		 result,
		 0 );

		ESEDB_TEST_ASSERT_NOT_EQUAL_INT(
		 "result",
		 result,
		 -3 );
	}
	ESEDB_TEST_ASSERT_LESS_THAN_INT(
	 "attempt",
	 attempt,
	 100000 );

	return( 1 );

on_error:
	*attempts_before_fail = -1;

	return( 0 );
}

#endif /* defined( HAVE_ESEDB_TEST_MEMORY ) */

/* Determines if a file contains the expected string
 * Returns 1 if it does or 0 if not
 */
int esedb_test_tools_export_handle_file_contains(
     const char *path,
     const char *expected_string )
{
	char data[ 4096 ];

	FILE *file_stream = NULL;
	size_t read_count = 0;

	file_stream = file_stream_open(
	               path,
	               FILE_STREAM_BINARY_OPEN_READ );

	if( file_stream == NULL )
	{
		return( 0 );
	}
	read_count = file_stream_read(
	              file_stream,
	              data,
	              sizeof( data ) - 1 );

	file_stream_close(
	 file_stream );

	data[ read_count ] = 0;

	return( strstr(
	         data,
	         expected_string ) != NULL );
}

/* Determines if a file starts with the expected data
 * Returns 1 if it does or 0 if not
 */
int esedb_test_tools_export_handle_file_starts_with(
     const char *path,
     const char *expected_data )
{
	char data[ 512 ];

	FILE *file_stream      = NULL;
	size_t expected_length = 0;
	size_t read_count      = 0;

	expected_length = narrow_string_length(
	                   expected_data );

	file_stream = file_stream_open(
	               path,
	               FILE_STREAM_BINARY_OPEN_READ );

	if( file_stream == NULL )
	{
		return( 0 );
	}
	read_count = file_stream_read(
	              file_stream,
	              data,
	              512 );

	file_stream_close(
	 file_stream );

	if( read_count < expected_length )
	{
		return( 0 );
	}
	return( memory_compare(
	         data,
	         expected_data,
	         expected_length ) == 0 );
}

/* Tests the export_handle_export_file function with a synthetic database image
 * Returns 1 if successful or 0 if not
 */
int esedb_test_tools_export_handle_export_file_image(
     void )
{
	export_handle_t *export_handle   = NULL;
	libbfio_handle_t *file_io_handle = NULL;
	libcerror_error_t *error         = NULL;
	FILE *notify_stream              = NULL;
	int result                       = 0;

	esedb_test_tools_export_handle_cleanup_export_directory();

	result = esedb_test_database_image_build(
	          esedb_test_tools_export_handle_database_image,
	          sizeof( esedb_test_tools_export_handle_database_image ),
	          4096,
	          0x11 );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = esedb_test_open_file_io_handle(
	          &file_io_handle,
	          esedb_test_tools_export_handle_database_image,
	          sizeof( esedb_test_tools_export_handle_database_image ),
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = export_handle_initialize(
	          &export_handle,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	notify_stream = tmpfile();

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "notify_stream",
	 notify_stream );

	export_handle->notify_stream = notify_stream;

	result = export_handle_set_export_mode(
	          export_handle,
	          _SYSTEM_STRING( "all" ),
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = export_handle_set_target_path(
	          export_handle,
	          _SYSTEM_STRING( "_esedb_test_image" ),
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = export_handle_create_items_export_path(
	          export_handle,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = esedb_test_tools_export_handle_export_image(
	          export_handle,
	          file_io_handle,
	          NULL,
	          0 );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Lines end in "\n" or "\r\n" depending on the platform
	 */
	result = esedb_test_tools_export_handle_file_starts_with(
	          "_esedb_test_image.export/Main.0",
	          "Id\tBoolean\tUint8\tInt16\tUint16\tUint32\tInt64\tCurrency\tDateTime\tFloat\tDouble\tGuid\tText\t"
	          "UnicodeText\tBinary\tLargeText\tLargeBinary\tMultiText\tCompressed\tLongText" );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* The values of record 1, without the floating-point values
	 */
	result = esedb_test_tools_export_handle_file_contains(
	          "_esedb_test_image.export/Main.0",
	          "\t000102030405060708090a0b0c0d0e0f\tHello\tHi\tdeadbeef\tTag\t"
	          "6162636465666768696a6b6c6d6e6f707172737475767778797a30313233343536373839\tHi; Yo\tseven bits\tHello world" );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = esedb_test_tools_export_handle_file_starts_with(
	          "_esedb_test_image.export/Template.1",
	          "TemplateId\tTemplateText" );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* The index is read from either the export or the table index directory
	 */
	result = esedb_test_tools_export_handle_file_starts_with(
	          "_esedb_test_image.export/ByIdAgain.1",
	          "3\t" );

	if( result == 0 )
	{
		result = esedb_test_tools_export_handle_file_starts_with(
		          "_esedb_test_image.export/Main/ByIdAgain.1",
		          "3\t" );
	}
	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Exporting a table that does not exist
	 */
	esedb_test_tools_export_handle_cleanup_export_directory();

	result = esedb_test_tools_export_handle_export_image(
	          export_handle,
	          file_io_handle,
	          _SYSTEM_STRING( "Nope" ),
	          4 );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Exporting a single table
	 */
	result = esedb_test_tools_export_handle_export_image(
	          export_handle,
	          file_io_handle,
	          _SYSTEM_STRING( "Derived" ),
	          7 );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = esedb_test_tools_export_handle_file_starts_with(
	          "_esedb_test_image.export/Derived.2",
	          "TemplateId\tTemplateText\tDerivedText" );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = esedb_test_tools_export_handle_file_starts_with(
	          "_esedb_test_image.export/Template.1",
	          "TemplateId" );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

#if defined( HAVE_ESEDB_TEST_MEMORY )

	result = esedb_test_tools_export_handle_export_image_memory_failures(
	          export_handle,
	          file_io_handle,
	          &esedb_test_malloc_attempts_before_fail );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = esedb_test_tools_export_handle_export_image_memory_failures(
	          export_handle,
	          file_io_handle,
	          &esedb_test_memset_attempts_before_fail );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = esedb_test_tools_export_handle_export_image_memory_failures(
	          export_handle,
	          file_io_handle,
	          &esedb_test_memcpy_attempts_before_fail );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = esedb_test_tools_export_handle_export_image_memory_failures(
	          export_handle,
	          file_io_handle,
	          &esedb_test_realloc_attempts_before_fail );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

#endif /* defined( HAVE_ESEDB_TEST_MEMORY ) */

	esedb_test_tools_export_handle_cleanup_export_directory();

	result = export_handle_free(
	          &export_handle,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = file_stream_close(
	          notify_stream );

	notify_stream = NULL;

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = esedb_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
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
	if( export_handle != NULL )
	{
		export_handle_free(
		 &export_handle,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	if( notify_stream != NULL )
	{
		file_stream_close(
		 notify_stream );
	}
	esedb_test_tools_export_handle_cleanup_export_directory();

	return( 0 );
}

/* The tables of the known database types, with the columns the exporters handle
 */
uint8_t esedb_test_tools_export_handle_table_image[ 8192 * ESEDB_TEST_DATABASE_IMAGE_NUMBER_OF_PAGES ];

esedb_test_database_image_column_t esedb_test_tools_export_handle_exchange_columns[ 33 ] = {
	{ "T1", 5, 0, "\x00\x00\x00\x00\x00\x00\xd0\x01", 8 },
	{ "Q1", 5, 0, "\xd2\x04\x00\x00\x00\x00\x00\x00", 8 },
	{ "X1", 5, 0, "\x05\x00\x00\x00\x00\x00\x00\x00", 8 },
	{ "S1", 9, 0, "\x73\x00\x74\x00\x72\x00\x00\x00", 8 },
	{ "T2", 9, 0, "\x00\x00\x00\x00\x00\x00\xd0\x01", 8 },
	{ "Q2", 9, 0, "\x00\x00\x00\x00\x00\x00\x16\x2e", 8 },
	{ "L1", 9, 0, "\x07\x00\x00\x00", 4 },
	{ "X2", 9, 0, "\x01\x02", 2 },
	{ "N300b", 9, 0, "\x00\x01\x02\x03\x04\x05\x06\x07\x08\x09\x0a\x0b\x0c\x0d\x0e\x0f", 16 },
	{ "N6762", 9, 0, "\x00\x01\x02\x03\x04\x05\x06\x07\x08\x09\x0a\x0b\x0c\x0d\x0e\x0f", 16 },
	{ "N676a", 9, 0, "\x00\x01\x02\x03\x04\x05\x06\x07\x08\x09\x0a\x0b\x0c\x0d\x0e\x0f", 16 },
	{ "N676c", 9, 0, "\x00\x01\x02\x03\x04\x05\x06\x07\x08\x09\x0a\x0b\x0c\x0d\x0e\x0f", 16 },
	{ "N67d0", 9, 0, "\x00\x01\x02\x03\x04\x05\x06\x07\x08\x09\x0a\x0b\x0c\x0d\x0e\x0f", 16 },
	{ "N3880", 9, 0, "\x00\x01\x02\x03\x04\x05\x06\x07\x08\x09\x0a\x0b\x0c\x0d\x0e\x0f", 16 },
	{ "N6720", 9, 0, "\x61\x00\x62\x00\x63\x00\x00\x00", 8 },
	{ "N6768", 9, 0, "\x61\x00\x62\x00\x63\x00\x00\x00", 8 },
	{ "Ne58", 9, 0, "\x01\x02\x00\x00\x00\x00\x00\x05\x20\x00\x00\x00\x20\x02\x00\x00", 16 },
	{ "Ne59", 9, 0, "\x01\x02\x00\x00\x00\x00\x00\x05\x20\x00\x00\x00\x20\x02\x00\x00", 16 },
	{ "N66a0", 9, 0, "\x01\x02\x00\x00\x00\x00\x00\x05\x20\x00\x00\x00\x20\x02\x00\x00", 16 },
	{ "N677f", 9, 0, "\xaa\xbb", 2 },
	{ "N1234", 9, 0, "\x55", 1 },
	{ "N3616", 9, 0, "\x66\x77", 2 },
	{ "N36d0", 9, 0, "\x66\x77", 2 },
	{ "N36d1", 9, 0, "\x66\x77", 2 },
	{ "N36d2", 9, 0, "\x66\x77", 2 },
	{ "N36d3", 9, 0, "\x66\x77", 2 },
	{ "N36d4", 9, 0, "\x66\x77", 2 },
	{ "N36d5", 9, 0, "\x66\x77", 2 },
	{ "N36d7", 9, 0, "\x66\x77", 2 },
	{ "N36dc", 9, 0, "\x66\x77", 2 },
	{ "I1", 4, 0, "\xfe\xff\xff\xff", 4 },
	{ "Empty", 9, 0, NULL, 0 },
	{ "MN667f", 9, 9, "\x04\x00\x06\x00\x11\x22\x33\x44", 8 }
};

esedb_test_database_image_column_t esedb_test_tools_export_handle_search_columns[ 17 ] = {
	{ "__SDID", 4, 0, "\x03\x00\x00\x00", 4 },
	{ "System_ThumbnailCacheId", 9, 0, "\x22\x11\x00\x00\x00\x00\x00\x00", 8 },
	{ "System_Size", 9, 0, "\x00\x10\x00\x00\x00\x00\x00\x00", 8 },
	{ "System_Kind", 9, 0, "\x1b\x02\x02\x4e\x76\x05\xde\x02", 8 },
	{ "System_Title", 9, 0, "\x14\x65\x6b\x61\x79\x70", 6 },
	{ "System_Author", 9, 0, "\x11\x70\x6e\x67\x78\x6a", 6 },
	{ "System_Comment", 9, 0, "\x18\x7a\x78", 3 },
	{ "System_ItemUrl", 9, 0, "\x1a\x06\x02\x8e\x90\x8d\x8e\x8a\x9c\x81\x82\x86\x98\x85\x86\x82\x84\x99\x9a\x9e\x80\x9d\x9e\x9a\x8c\x91\x92\x96\x88\x95\x96\x92\xb4\xa9\xaa\xae\xb0\xad\xae\xaa\xbc\xa1\xa2\xa6\xb8\xa5\xa6\xa2\xa4\xb9\xba\xbe\xa0\xbd\xbe\xba\xac\xb1\xb2\xb6\xa8\xb5\xb6\xb2\xd4\xc9\xca\xce\xd0\xcd\xce\xca\xdc\xc1\xc2\xc6\xd8\xc5\xc6\xc2\xc4\xd9\xda\xde\xc0\xdd\xde\xda\xcc\xd1\xd2\xd6\xc8\xd5\xd6\xd2\xf4\xe9\xea\xee\xf0\xed\xee\xea\xfc\xe1\xe2\xe6\xf8\xe5\xe6\xe2\xe4\xf9\xfa\xfe\xe0\xfd\xfe\xfa\xec\xf1\xf2\xf6\xe8\xf5\xf6\xf2\x14\x09\x0a\x86\x98\x85\x86\x82\x94\x89\x8a\x8e\x90\x8d\x8e\x8a\x8c\x91\x92\x96\x88\x95\x96\x92\x84\x99\x9a\x9e\x80\x9d\x9e\x9a\xbc\xa1\xa2\xa6\xb8\xa5\xa6\xa2\xb4\xa9\xaa\xae\xb0\xad\xae\xaa\xac\xb1\xb2\xb6\xa8\xb5\xb6\xb2\xa4\xb9\xba\xbe\xa0\xbd\xbe\xba\xdc\xc1\xc2\xc6\xd8\xc5\xc6\xc2\xd4\xc9\xca\xce\xd0\xcd\xce\xca\xcc\xd1\xd2\xd6\xc8\xd5\xd6\xd2\xc4\xd9\xda\xde\xc0\xdd\xde\xda\xfc\xe1\xe2\xe6\xf8\xe5\xe6\xe2\xf4\xe9\xea\xee\xf0\xed\xee\xea\xec\xf1\xf2\xf6\xe8\xf5\xf6\xf2\xe4\xf9\xfa\xfe\xe0\xfd\xfe\xfa\x1c\x01\x02\x73\x70\x63\x60\x63\x79\x09\x64\x0e\x10\x0d\x0e", 271 },
	{ "System_Subject", 9, 0, "\x10\x08\x02\x07\x10", 5 },
	{ "System_FileName", 11, 5, "\x01\x00\x00\x00", 4 },
	{ "System_Identity", 9, 9, "\x04\x00\x0a\x00\x14\x65\x6b\x61\x79\x70\x11\x70\x6e\x67\x78\x6a", 16 },
	{ "System_DueDate", 9, 0, "\x00\x00\x00\x00\x00\x00\xd0\x01", 8 },
	{ "System_EndDate", 9, 0, "\x00\x00\x00\x00\x00\x00\xd0\x01", 8 },
	{ "System_Other", 9, 0, "\x01", 1 },
	{ "Number", 4, 0, "\x09\x00\x00\x00", 4 },
	{ "System_ItemDate", 9, 0, NULL, 0 },
	{ "System_ItemName", 9, 0, NULL, 0 }
};

esedb_test_database_image_column_t esedb_test_tools_export_handle_search_xp_columns[ 4 ] = {
	{ "__SDID", 9, 0, "\x03\x00\x00\x00", 4 },
	{ "System_Size", 9, 0, "\x2a\x2a\x2a\x2a\x2a\x2a\x2a\x2a", 8 },
	{ "System_ThumbnailCacheId", 5, 0, "\x02\x00\x00\x00\x00\x00\x00\x00", 8 },
	{ "LastModified", 9, 0, "\x01\xd0\x00\x00\x00\x00\x00\x00", 8 }
};

esedb_test_database_image_column_t esedb_test_tools_export_handle_gthr_columns[ 5 ] = {
	{ "FileName1", 9, 0, "\x6f\x00\x6e\x00\x65\x00\x00\x00", 8 },
	{ "FileName2", 9, 0, "\x74\x00\x77\x00\x6f\x00\x00\x00", 8 },
	{ "LastModified", 9, 0, "\x01\xd0\x00\x00\x00\x00\x00\x00", 8 },
	{ "Other", 9, 0, "\x01", 1 },
	{ "Number", 4, 0, "\x09\x00\x00\x00", 4 }
};

esedb_test_database_image_column_t esedb_test_tools_export_handle_section_columns[ 2 ] = {
	{ "Other", 9, 0, "\x01", 1 },
	{ "Number", 4, 0, "\x09\x00\x00\x00", 4 }
};

esedb_test_database_image_column_t esedb_test_tools_export_handle_version_columns[ 3 ] = {
	{ "ConfigTimeStamp", 9, 0, "\x00\x00\x00\x00\x00\x00\xd0\x01", 8 },
	{ "AnalyzeTimeStamp", 9, 0, "\x00\x00\x00\x00\x00\x00\xd0\x01", 8 },
	{ "Other", 9, 0, "\x01", 1 }
};

esedb_test_database_image_column_t esedb_test_tools_export_handle_web_columns[ 11 ] = {
	{ "SyncTime", 15, 0, "\x00\x00\x00\x00\x00\x00\xd0\x01", 8 },
	{ "ExpiryTime", 15, 0, "\x00\x00\x00\x00\x00\x00\xd0\x01", 8 },
	{ "AccessedTime", 15, 0, "\x00\x00\x00\x00\x00\x00\xd0\x01", 8 },
	{ "CreationTime", 15, 0, "\x00\x00\x00\x00\x00\x00\xd0\x01", 8 },
	{ "ModifiedTime", 15, 0, "\x00\x00\x00\x00\x00\x00\xd0\x01", 8 },
	{ "LastAccessTime", 15, 0, "\x00\x00\x00\x00\x00\x00\xd0\x01", 8 },
	{ "LastScavengeTime", 15, 0, "\x00\x00\x00\x00\x00\x00\xd0\x01", 8 },
	{ "RequestHeaders", 11, 5, "\x01\x00\x00\x00", 4 },
	{ "ResponseHeaders", 9, 0, "\x4f\x4b", 2 },
	{ "Number", 15, 0, "\x09\x00\x00\x00\x00\x00\x00\x00", 8 },
	{ "Other", 9, 0, "\x01", 1 }
};

esedb_test_database_image_column_t esedb_test_tools_export_handle_srum_columns[ 4 ] = {
	{ "TimeStamp", 8, 0, "\x00\x00\x00\x00\x10\x82\xe4\x40", 8 },
	{ "ConnectStartTime", 15, 0, "\x00\x00\x00\x00\x00\x00\xd0\x01", 8 },
	{ "Number", 4, 0, "\x09\x00\x00\x00", 4 },
	{ "Other", 8, 0, "\x00\x00\x00\x00\x00\x00\xd0\x01", 8 }
};

esedb_test_database_image_column_t esedb_test_tools_export_handle_generic_columns[ 38 ] = {
	{ "Float", 6, 0, "\x00\x00\xc0\x3f", 4 },
	{ "NullFloat", 6, 0, NULL, 0 },
	{ "Bool", 1, 0, "\x00", 1 },
	{ "NullBool", 1, 0, NULL, 0 },
	{ "U8", 2, 0, "\x05", 1 },
	{ "NullU8", 2, 0, NULL, 0 },
	{ "I16", 3, 0, "\xff\xff", 2 },
	{ "NullI16", 3, 0, NULL, 0 },
	{ "U16", 17, 0, "\xff\xff", 2 },
	{ "NullU16", 17, 0, NULL, 0 },
	{ "I32", 4, 0, "\xff\xff\xff\xff", 4 },
	{ "NullI32", 4, 0, NULL, 0 },
	{ "U32", 14, 0, "\xff\xff\xff\xff", 4 },
	{ "NullU32", 14, 0, NULL, 0 },
	{ "Currency", 5, 0, "\x01\x00\x00\x00\x00\x00\x00\x00", 8 },
	{ "NullCurrency", 5, 0, NULL, 0 },
	{ "I64", 15, 0, "\xff\xff\xff\xff\xff\xff\xff\xff", 8 },
	{ "NullI64", 15, 0, NULL, 0 },
	{ "DateTime", 8, 0, "\x00\x00\x00\x00\x00\x00\xd0\x01", 8 },
	{ "NullDateTime", 8, 0, NULL, 0 },
	{ "Double", 7, 0, "\x00\x00\x00\x00\x00\x00\x04\x40", 8 },
	{ "NullDouble", 7, 0, NULL, 0 },
	{ "Guid", 16, 0, "\x00\x01\x02\x03\x04\x05\x06\x07\x08\x09\x0a\x0b\x0c\x0d\x0e\x0f", 16 },
	{ "NullGuid", 16, 0, NULL, 0 },
	{ "Binary", 9, 0, "\xca\xfe", 2 },
	{ "NullBinary", 9, 0, NULL, 0 },
	{ "LargeBinary", 11, 0, "\xbe\xef", 2 },
	{ "NullLargeBinary", 11, 0, NULL, 0 },
	{ "Text", 10, 0, "\x74\x65\x78\x74", 4 },
	{ "NullText", 10, 0, NULL, 0 },
	{ "LargeText", 12, 0, "\x6c\x61\x72\x67\x65", 5 },
	{ "NullLargeText", 12, 0, NULL, 0 },
	{ "CompressedText", 12, 2, "\x10\xf3\xb2\xbd\xec\x06\x89\xd3\xf4\x39", 10 },
	{ "CompressedBinary", 11, 2, "\x10\xf3\xb2\xbd\xec\x06\x89\xd3\xf4\x39", 10 },
	{ "MultiText", 10, 9, "\x04\x00\x06\x00\x61\x62\x63\x64", 8 },
	{ "LongBinary", 11, 5, "\x01\x00\x00\x00", 4 },
	{ "LongText", 12, 5, "\x01\x00\x00\x00", 4 },
	{ "MultiBinary", 9, 9, "\x04\x00\x05\x00\x01\x02\x03", 7 }
};

/* Exports a record of the table SystemIndex_0A with the Windows-1252 codepage
 */
int esedb_test_tools_export_handle_export_record_systemindex_0a(
     libesedb_record_t *record,
     FILE *record_file_stream,
     log_handle_t *log_handle,
     libcerror_error_t **error )
{
	return( windows_search_export_record_systemindex_0a(
	         record,
	         1252,
	         record_file_stream,
	         log_handle,
	         error ) );
}

typedef struct esedb_test_tools_export_handle_table esedb_test_tools_export_handle_table_t;

struct esedb_test_tools_export_handle_table
{
	/* The table name
	 */
	const char *name;

	/* The columns
	 */
	esedb_test_database_image_column_t *columns;

	/* The number of columns
	 */
	int number_of_columns;

	/* The data of long value 1, or NULL if not used
	 */
	const char *long_value_data;

	/* The size of the data of long value 1
	 */
	size_t long_value_data_size;

	/* The values of the record as they are expected in the export file
	 */
	const char *expected_values;

	/* The function that exports a record of the table
	 */
	int (*export_record)(
	       libesedb_record_t *record,
	       FILE *record_file_stream,
	       log_handle_t *log_handle,
	       libcerror_error_t **error );
};

esedb_test_tools_export_handle_table_t esedb_test_tools_export_handle_tables[ 14 ] = {
	{ "Msg", esedb_test_tools_export_handle_exchange_columns, 33, NULL, 0,
	  "Nov 14, 2014 11:41:59.374438400\t0x4d2\t5\ts\\0t\\0r\\0\\0\tNov 14, 2014 11:41:5"
	  "9.374438400\t0x162e\t07000000\t0102\t00010203-0405-0607-0809-0a0b0c0d0e0f\t00010"
	  "2030405060708090a0b0c0d0e0f\t000102030405060708090a0b0c0d0e0f\t00010203040506070"
	  "8090a0b0c0d0e0f\t000102030405060708090a0b0c0d0e0f\t000102030405060708090a0b0c0d0"
	  "e0f\ta\\0b\\0c\\0\\0\t6100620063000000\t01020000000000052000000020020000\t010200"
	  "00000000052000000020020000\t01020000000000052000000020020000\taabb\t55"
	  "\t6677\t6677\t6677\t6677\t6677\t6677\t6677\t6677\t6677\t-2\t",
	  &exchange_export_record_msg },
	{ "Global", esedb_test_tools_export_handle_exchange_columns, 33, NULL, 0,
	  "Nov 14, 2014 11:41:59.374438400\t0x4d2\t5\ts\\0t\\0r\\0\\0\tNov 14, 2014 11:41:5"
	  "9.374438400\t0x162e\t07000000\t0102\t000102030405060708090a0b0c0d0e0f\t00010203-"
	  "0405-0607-0809-0a0b0c0d0e0f\t00010203-0405-0607-0809-0a0b0c0d0e0f\t0001020304050"
	  "60708090a0b0c0d0e0f\t000102030405060708090a0b0c0d0e0f\t000102030405060708090a0b0"
	  "c0d0e0f\t6100620063000000\ta\\0b\\0c\\0\\0\t01020000000000052000000020020000\t01"
	  "020000000000052000000020020000\t01020000000000052000000020020000\taabb\t55"
	  "\t6677\t6677\t6677\t6677\t6677\t6677\t6677\t6677\t6677\t-2\t",
	  &exchange_export_record_global },
	{ "Folders", esedb_test_tools_export_handle_exchange_columns, 33, NULL, 0,
	  "Nov 14, 2014 11:41:59.374438400\t0x4d2\t5\ts\\0t\\0r\\0\\0\tNov 14, 2014 11:41:5"
	  "9.374438400\t0x162e\t07000000\t0102\t000102030405060708090a0b0c0d0e0f\t000102030"
	  "405060708090a0b0c0d0e0f\t000102030405060708090a0b0c0d0e0f\t000102030405060708090"
	  "a0b0c0d0e0f\t000102030405060708090a0b0c0d0e0f\t00010203-0405-0607-0809-0a0b0c0d0"
	  "e0f\t6100620063000000\t6100620063000000\tS-1-5-32-544\tS-1-5-32-544\t01020000000"
	  "000052000000020020000\taabb\t55"
	  "\t6677\t6677\t6677\t6677\t6677\t6677\t6677\t6677\t6677\t-2\t",
	  &exchange_export_record_folders },
	{ "Mailbox", esedb_test_tools_export_handle_exchange_columns, 33, NULL, 0,
	  "Nov 14, 2014 11:41:59.374438400\t0x4d2\t5\ts\\0t\\0r\\0\\0\tNov 14, 2014 11:41:5"
	  "9.374438400\t0x162e\t07000000\t0102\t000102030405060708090a0b0c0d0e0f\t000102030"
	  "405060708090a0b0c0d0e0f\t00010203-0405-0607-0809-0a0b0c0d0e0f\t00010203-0405-060"
	  "7-0809-0a0b0c0d0e0f\t000102030405060708090a0b0c0d0e0f\t000102030405060708090a0b0"
	  "c0d0e0f\t6100620063000000\t6100620063000000\t01020000000000052000000020020000\t0"
	  "1020000000000052000000020020000\tS-1-5-32-544\taabb\t55"
	  "\t6677\t6677\t6677\t6677\t6677\t6677\t6677\t6677\t6677\t-2\t",
	  &exchange_export_record_mailbox },
	{ "PerUserRead", esedb_test_tools_export_handle_exchange_columns, 33, NULL, 0,
	  "Nov 14, 2014 11:41:59.374438400\t0x4d2\t5\t7300740072000000\tNov 14, 2014 11:41:"
	  "59.374438400\t0x162e\t07000000\t0102\t000102030405060708090a0b0c0d0e0f\t00010203"
	  "0405060708090a0b0c0d0e0f\t000102030405060708090a0b0c0d0e0f\t00010203-0405-0607-0"
	  "809-0a0b0c0d0e0f\t00010203-0405-0607-0809-0a0b0c0d0e0f\t000102030405060708090a0b"
	  "0c0d0e0f\t6100620063000000\t6100620063000000\t01020000000000052000000020020000\t"
	  "01020000000000052000000020020000\t01020000000000052000000020020000\taabb\t55"
	  "\t6677\t6677\t6677\t6677\t6677\t6677\t6677\t6677\t6677\t-2\t",
	  &exchange_export_record_per_user_read },
	{ "SystemIndex_0A", esedb_test_tools_export_handle_search_columns, 17, "\x14\x65\x6b\x61\x79\x70", 6,
	  "3\t2211000000000000\t4096\tHi\teight\tplain\t\thuffman\t\teight\teight; plain\tNov 14, 2014"
	  " 11:41:59.374438400\tNov 14, 2014 11:41:59.374438400\t01\t9\t\t",
	  &esedb_test_tools_export_handle_export_record_systemindex_0a },
	{ "SystemIndex_0A", esedb_test_tools_export_handle_search_xp_columns, 4, NULL, 0,
	  "50331648\t********\t0200000000000000\t01d0000000000000",
	  &esedb_test_tools_export_handle_export_record_systemindex_0a },
	{ "SystemIndex_Gthr", esedb_test_tools_export_handle_gthr_columns, 5, NULL, 0,
	  "one\ttwo\tNov 14, 2014 11:41:59.374438400\t01\t9",
	  &windows_search_export_record_systemindex_gthr },
	{ "SmTblSection", esedb_test_tools_export_handle_section_columns, 2, NULL, 0,
	  "01\t9",
	  &windows_security_export_record_smtblsection },
	{ "SmTblVersion", esedb_test_tools_export_handle_version_columns, 3, NULL, 0,
	  "Nov 14, 2014 11:41:59.374438400\tNov 14, 2014 11:41:59.374438400\t01",
	  &windows_security_export_record_smtblversion },
	{ "Containers", esedb_test_tools_export_handle_web_columns, 11, "\x4c\x56\x00", 3,
	  "130604389193744384\t130604389193744384\t130604389193744384\t130604389193744384\t1306"
	  "04389193744384\tNov 14, 2014 11:41:59.374438400\tNov 14, 2014 11:41:59.374438400\t4"
	  "c5600\t4f4b\t9\t01",
	  &webcache_export_record_containers },
	{ "Container_1", esedb_test_tools_export_handle_web_columns, 11, "\x4c\x56\x00", 3,
	  "130604389193744384\t130604389193744384\t130604389193744384\t130604389193744384\t1306"
	  "04389193744384\t130604389193744384\t130604389193744384\t4c5600\t4f4b\t9\t01",
	  &webcache_export_record_container },
	{ "{D10CA2FE-6FCF-4F6D-848E-B2E99266FA86}", esedb_test_tools_export_handle_srum_columns, 4, NULL, 0,
	  "Dec 27, 2014 12:00:00.000000000\tNov 14, 2014 11:41:59.374438400\t9\tNov 14, 2014 1"
	  "1:41:59.374438400",
	  &srumdb_export_record_guid },
	{ "Generic", esedb_test_tools_export_handle_generic_columns, 38, "\x6c\x6f\x6e\x67\x00", 5,
	  "\tfalse\t\t5\t\t-1\t\t65535\t\t-1\t\t4294967295\t\t1\t\t-1\t\tNov 14, 2014 11:41:59.374438400\t\t"
	  "2.500000\t\t000102030405060708090a0b0c0d0e0f\t\tcafe\t\tbeef\t\ttext\t\tlarge\t\tseven bits\t"
	  "736576656e2062697473\tab; cd\t6c6f6e6700\tlong",
	  &export_handle_export_record } };

/* Columns with a value that has an invalid size
 */
esedb_test_database_image_column_t esedb_test_tools_export_handle_invalid_columns[ 14 ] = {
	{ "T1", 5, 0, "\x01", 1 },
	{ "Q1", 5, 0, "\x01", 1 },
	{ "Ne58", 9, 0, "\x01", 1 },
	{ "T2", 9, 0, "\x01", 1 },
	{ "Q2", 9, 0, "\x01", 1 },
	{ "N66a0", 9, 0, "\x01", 1 },
	{ "System_Size", 9, 0, "\x01", 1 },
	{ "System_DueDate", 9, 0, "\x01", 1 },
	{ "__SDID", 9, 0, "\x01", 1 },
	{ "LastModified", 9, 0, "\x01", 1 },
	{ "ConfigTimeStamp", 9, 0, "\x01", 1 },
	{ "TimeStamp", 8, 0, "\x01\x01\x01\x01", 4 },
	{ "LastAccessTime", 15, 0, "\x01", 1 },
	{ "Bad", 8, 0, "\x01", 1 }
};

const char *esedb_test_tools_export_handle_invalid_table_names[ 14 ] = {
	"Msg",
	"Msg",
	"Folders",
	"Msg",
	"Msg",
	"Mailbox",
	"SystemIndex_0A",
	"SystemIndex_0A",
	"SystemIndex_0A",
	"SystemIndex_Gthr",
	"SmTblVersion",
	"{D10CA2FE-6FCF-4F6D-848E-B2E99266FA86}",
	"Containers",
	"Generic" };

/* Exports a database image with a single table
 * Returns the result of the export or -2 on error
 */
int esedb_test_tools_export_handle_export_single_table(
     const char *table_name,
     const esedb_test_database_image_column_t *columns,
     int number_of_columns,
     const char *long_value_data,
     size_t long_value_data_size,
     int *attempts_before_fail,
     int attempt )
{
	export_handle_t *export_handle   = NULL;
	libbfio_handle_t *file_io_handle = NULL;
	libcerror_error_t *error         = NULL;
	FILE *notify_stream              = NULL;
	int result                       = -2;

	esedb_test_tools_export_handle_cleanup_export_directory();

	if( esedb_test_database_image_build_table(
	     esedb_test_tools_export_handle_table_image,
	     sizeof( esedb_test_tools_export_handle_table_image ),
	     table_name,
	     columns,
	     number_of_columns,
	     (const uint8_t *) long_value_data,
	     long_value_data_size ) != 1 )
	{
		goto on_exit;
	}
	notify_stream = tmpfile();

	if( ( notify_stream == NULL )
	 || ( esedb_test_open_file_io_handle(
	       &file_io_handle,
	       esedb_test_tools_export_handle_table_image,
	       sizeof( esedb_test_tools_export_handle_table_image ),
	       &error ) != 1 )
	 || ( export_handle_initialize(
	       &export_handle,
	       &error ) != 1 ) )
	{
		goto on_exit;
	}
	export_handle->notify_stream = notify_stream;

	if( ( export_handle_set_target_path(
	       export_handle,
	       _SYSTEM_STRING( "_esedb_test_table" ),
	       &error ) != 1 )
	 || ( export_handle_create_items_export_path(
	       export_handle,
	       &error ) != 1 ) )
	{
		goto on_exit;
	}
	/* Only the export itself is tested with failing memory functions
	 */
	if( attempts_before_fail != NULL )
	{
		*attempts_before_fail = attempt;
	}
	result = esedb_test_tools_export_handle_export_image(
	          export_handle,
	          file_io_handle,
	          NULL,
	          0 );

	/* Disarm a failure that was not triggered by the export, so the clean up does not trigger it
	 */
	if( ( attempts_before_fail != NULL )
	 && ( *attempts_before_fail != -1 ) )
	{
		*attempts_before_fail = -2;
	}
on_exit:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( export_handle != NULL )
	{
		export_handle_free(
		 &export_handle,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	if( notify_stream != NULL )
	{
		file_stream_close(
		 notify_stream );
	}
	return( result );
}

/* Tests the export of the tables of the known database types
 * Returns 1 if successful or 0 if not
 */
int esedb_test_tools_export_handle_export_database_types(
     void )
{
	char path[ 128 ];

	esedb_test_tools_export_handle_table_t *table = NULL;
	int number_of_invalid_columns                 = 0;
	int number_of_tables                          = 0;
	int result                                    = 0;
	int table_index                               = 0;

#if defined( HAVE_ESEDB_TEST_MEMORY )
	int *attempts_before_fail[ 4 ]                = {
		&esedb_test_malloc_attempts_before_fail, &esedb_test_memset_attempts_before_fail,
		&esedb_test_memcpy_attempts_before_fail, &esedb_test_realloc_attempts_before_fail };

	int attempt           = 0;
	int failure_triggered = 0;
	int function_index    = 0;
#endif

	number_of_tables = (int) ( sizeof( esedb_test_tools_export_handle_tables ) / sizeof( esedb_test_tools_export_handle_table_t ) );

	for( table_index = 0;
	     table_index < number_of_tables;
	     table_index++ )
	{
		table = &( esedb_test_tools_export_handle_tables[ table_index ] );

		result = esedb_test_tools_export_handle_export_single_table(
		          table->name,
		          table->columns,
		          table->number_of_columns,
		          table->long_value_data,
		          table->long_value_data_size,
		          NULL,
		          0 );

		ESEDB_TEST_ASSERT_EQUAL_INT(
		 table->name,
		 result,
		 1 );

		if( narrow_string_snprintf(
		     path,
		     128,
		     "_esedb_test_table.export/%s.0",
		     table->name ) < 0 )
		{
			goto on_error;
		}
		result = esedb_test_tools_export_handle_file_contains(
		          path,
		          table->expected_values );

		ESEDB_TEST_ASSERT_EQUAL_INT(
		 table->name,
		 result,
		 1 );

#if defined( HAVE_ESEDB_TEST_MEMORY )

		for( function_index = 0;
		     function_index < 4;
		     function_index++ )
		{
			for( attempt = 0;
			     attempt < 100000;
			     attempt++ )
			{
				result = esedb_test_tools_export_handle_export_single_table(
				          table->name,
				          table->columns,
				          table->number_of_columns,
				          table->long_value_data,
				          table->long_value_data_size,
				          attempts_before_fail[ function_index ],
				          attempt );

				failure_triggered                           = ( *( attempts_before_fail[ function_index ] ) == -1 );
				*( attempts_before_fail[ function_index ] ) = -1;

				if( failure_triggered == 0 )
				{
					break;
				}
				ESEDB_TEST_ASSERT_NOT_EQUAL_INT(
				 table->name,
				 result,
				 0 );

				ESEDB_TEST_ASSERT_NOT_EQUAL_INT(
				 table->name,
				 result,
				 -3 );
			}
			ESEDB_TEST_ASSERT_LESS_THAN_INT(
			 "attempt",
			 attempt,
			 100000 );
		}
#endif /* defined( HAVE_ESEDB_TEST_MEMORY ) */
	}
	/* A value with an invalid size must fail the export
	 */
	number_of_invalid_columns = (int) ( sizeof( esedb_test_tools_export_handle_invalid_columns ) / sizeof( esedb_test_database_image_column_t ) );

	for( table_index = 0;
	     table_index < number_of_invalid_columns;
	     table_index++ )
	{
		result = esedb_test_tools_export_handle_export_single_table(
		          esedb_test_tools_export_handle_invalid_table_names[ table_index ],
		          &( esedb_test_tools_export_handle_invalid_columns[ table_index ] ),
		          1,
		          NULL,
		          0,
		          NULL,
		          0 );

		ESEDB_TEST_ASSERT_EQUAL_INT(
		 esedb_test_tools_export_handle_invalid_columns[ table_index ].name,
		 result,
		 -1 );
	}
	esedb_test_tools_export_handle_cleanup_export_directory();

	return( 1 );

on_error:
#if defined( HAVE_ESEDB_TEST_MEMORY )
	for( function_index = 0;
	     function_index < 4;
	     function_index++ )
	{
		*( attempts_before_fail[ function_index ] ) = -1;
	}
#endif
	esedb_test_tools_export_handle_cleanup_export_directory();

	return( 0 );
}

/* A call that must fail with an error
 */
#define ESEDB_TEST_TOOLS_EXPORT_HANDLE_ASSERT_ERROR( expression ) \
	result = expression; \
	ESEDB_TEST_ASSERT_EQUAL_INT( "result", result, -1 ); \
	ESEDB_TEST_ASSERT_IS_NOT_NULL( "error", error ); \
	libcerror_error_free( &error )

/* Opens a database image with a single table and retrieves its record
 * Returns 1 if successful or -1 on error
 */
int esedb_test_tools_export_handle_open_record(
     const char *table_name,
     const esedb_test_database_image_column_t *columns,
     int number_of_columns,
     const uint8_t *long_value_data,
     size_t long_value_data_size,
     libbfio_handle_t **file_io_handle,
     libesedb_file_t **file,
     libesedb_table_t **table,
     libesedb_record_t **record,
     libcerror_error_t **error )
{
	if( ( esedb_test_database_image_build_table(
	       esedb_test_tools_export_handle_table_image,
	       sizeof( esedb_test_tools_export_handle_table_image ),
	       table_name,
	       columns,
	       number_of_columns,
	       long_value_data,
	       long_value_data_size ) != 1 )
	 || ( esedb_test_open_file_io_handle(
	       file_io_handle,
	       esedb_test_tools_export_handle_table_image,
	       sizeof( esedb_test_tools_export_handle_table_image ),
	       error ) != 1 )
	 || ( libesedb_file_initialize(
	       file,
	       error ) != 1 )
	 || ( libesedb_file_open_file_io_handle(
	       *file,
	       *file_io_handle,
	       LIBESEDB_OPEN_READ,
	       error ) != 1 )
	 || ( libesedb_file_get_table(
	       *file,
	       0,
	       table,
	       error ) != 1 )
	 || ( libesedb_table_get_record(
	       *table,
	       0,
	       record,
	       error ) != 1 ) )
	{
		return( -1 );
	}
	return( 1 );
}

/* Frees the record, table, file and file IO handle, if set
 * Returns 1 if successful or -1 on error
 */
int esedb_test_tools_export_handle_close_record(
     libbfio_handle_t **file_io_handle,
     libesedb_file_t **file,
     libesedb_table_t **table,
     libesedb_record_t **record,
     libcerror_error_t **error )
{
	int result = 1;

	if( *record != NULL )
	{
		if( libesedb_record_free(
		     record,
		     error ) != 1 )
		{
			result = -1;
		}
	}
	if( *table != NULL )
	{
		if( libesedb_table_free(
		     table,
		     error ) != 1 )
		{
			result = -1;
		}
	}
	if( *file != NULL )
	{
		if( libesedb_file_free(
		     file,
		     error ) != 1 )
		{
			result = -1;
		}
	}
	if( *file_io_handle != NULL )
	{
		if( libbfio_handle_free(
		     file_io_handle,
		     error ) != 1 )
		{
			result = -1;
		}
	}
	return( result );
}

/* Tests the record export functions with records that cannot be read
 * Returns 1 if successful or 0 if not
 */
int esedb_test_tools_export_handle_export_broken_records(
     void )
{
	char long_name[ 261 ];

	esedb_test_database_image_column_t long_name_column = { long_name, 9, 0, "\x01", 1 };

	esedb_test_tools_export_handle_table_t *export_table = NULL;
	libbfio_handle_t *file_io_handle                     = NULL;
	libcdata_array_t *values_array                       = NULL;
	libcerror_error_t *error                             = NULL;
	libesedb_file_t *file                                = NULL;
	libesedb_record_t *record                            = NULL;
	libesedb_table_t *table                              = NULL;
	intptr_t *record_value                               = NULL;
	FILE *stream                                         = NULL;
	int number_of_tables                                 = 0;
	int number_of_values                                 = 0;
	int result                                           = 0;
	int table_index                                      = 0;
	int value_index                                      = 0;

	stream = tmpfile();

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "stream",
	 stream );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "long_name",
	 memory_set(
	  long_name,
	  'a',
	  260 ) );

	long_name[ 260 ] = 0;

	number_of_tables = (int) ( sizeof( esedb_test_tools_export_handle_tables ) / sizeof( esedb_test_tools_export_handle_table_t ) );

	for( table_index = 0;
	     table_index < number_of_tables;
	     table_index++ )
	{
		export_table = &( esedb_test_tools_export_handle_tables[ table_index ] );

		/* Column names longer than 255 characters are not supported by the type specific exporters
		 */
		if( export_table->export_record != &export_handle_export_record )
		{
			result = esedb_test_tools_export_handle_open_record(
			          export_table->name,
			          &long_name_column,
			          1,
			          NULL,
			          0,
			          &file_io_handle,
			          &file,
			          &table,
			          &record,
			          &error );

			ESEDB_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			ESEDB_TEST_TOOLS_EXPORT_HANDLE_ASSERT_ERROR(
			 export_table->export_record(
			  record,
			  stream,
			  NULL,
			  &error ) );

			result = esedb_test_tools_export_handle_close_record(
			          &file_io_handle,
			          &file,
			          &table,
			          &record,
			          &error );

			ESEDB_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );
		}
		result = esedb_test_tools_export_handle_open_record(
		          export_table->name,
		          export_table->columns,
		          export_table->number_of_columns,
		          NULL,
		          0,
		          &file_io_handle,
		          &file,
		          &table,
		          &record,
		          &error );

		ESEDB_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		ESEDB_TEST_TOOLS_EXPORT_HANDLE_ASSERT_ERROR(
		 export_table->export_record(
		  NULL,
		  stream,
		  NULL,
		  &error ) );

		ESEDB_TEST_TOOLS_EXPORT_HANDLE_ASSERT_ERROR(
		 export_table->export_record(
		  record,
		  NULL,
		  NULL,
		  &error ) );

		values_array = ( (libesedb_internal_record_t *) record )->values_array;

		( (libesedb_internal_record_t *) record )->values_array = NULL;

		result = export_table->export_record(
		          record,
		          stream,
		          NULL,
		          &error );

		( (libesedb_internal_record_t *) record )->values_array = values_array;

		ESEDB_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		ESEDB_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );

		result = libcdata_array_get_number_of_entries(
		          values_array,
		          &number_of_values,
		          &error );

		ESEDB_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		/* Remove one value at a time
		 */
		for( value_index = 0;
		     value_index < number_of_values;
		     value_index++ )
		{
			result = libcdata_array_get_entry_by_index(
			          values_array,
			          value_index,
			          &record_value,
			          &error );

			ESEDB_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			result = libcdata_array_set_entry_by_index(
			          values_array,
			          value_index,
			          NULL,
			          &error );

			ESEDB_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			result = export_table->export_record(
			          record,
			          stream,
			          NULL,
			          &error );

			(void) libcdata_array_set_entry_by_index(
			        values_array,
			        value_index,
			        record_value,
			        NULL );

			ESEDB_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			ESEDB_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
		result = esedb_test_tools_export_handle_close_record(
		          &file_io_handle,
		          &file,
		          &table,
		          &record,
		          &error );

		ESEDB_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );
	}
	result = file_stream_close(
	          stream );

	stream = NULL;

	ESEDB_TEST_ASSERT_EQUAL_INT(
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
	esedb_test_tools_export_handle_close_record(
	 &file_io_handle,
	 &file,
	 &table,
	 &record,
	 NULL );

	if( stream != NULL )
	{
		file_stream_close(
		 stream );
	}
	return( 0 );
}


/* Tests the value export functions with a value that cannot be read
 * Returns 1 if successful or 0 if not
 */
int esedb_test_tools_export_handle_export_invalid_values(
     void )
{
	/* The functions that export a value with a byte order
	 */
	static int (*byte_order_functions[ 11 ])( libesedb_record_t *, int, uint8_t, FILE *, libcerror_error_t ** ) = {
		&exchange_export_record_value_32bit,
		&exchange_export_record_value_64bit,
		&exchange_export_record_value_filetime,
		&exchange_export_record_value_guid,
		&export_filetime,
		&export_floatingtime,
		&windows_search_export_record_value_32bit,
		&windows_search_export_record_value_filetime,
		&windows_search_export_record_value_utf16_string,
		&windows_security_export_record_value_filetime,
		&windows_security_export_record_value_utf16_string };

	/* The functions that export a value without a byte order
	 */
	static int (*data_functions[ 5 ])( libesedb_record_t *, int, FILE *, libcerror_error_t ** ) = {
		&exchange_export_record_binary_data,
		&exchange_export_record_value_mapi_entryid,
		&exchange_export_record_value_mapi_multi_value,
		&exchange_export_record_value_sid,
		&exchange_export_record_value_string };

	libbfio_handle_t *file_io_handle = NULL;
	libcerror_error_t *error         = NULL;
	libesedb_file_t *file            = NULL;
	libesedb_record_t *record        = NULL;
	libesedb_table_t *table          = NULL;
	FILE *stream                     = NULL;
	int function_index               = 0;
	int result                       = 0;

	stream = tmpfile();

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "stream",
	 stream );

	result = esedb_test_tools_export_handle_open_record(
	          "Msg",
	          esedb_test_tools_export_handle_exchange_columns,
	          33,
	          NULL,
	          0,
	          &file_io_handle,
	          &file,
	          &table,
	          &record,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	for( function_index = 0;
	     function_index < 11;
	     function_index++ )
	{
		ESEDB_TEST_TOOLS_EXPORT_HANDLE_ASSERT_ERROR(
		 byte_order_functions[ function_index ](
		  record,
		  -1,
		  _BYTE_STREAM_ENDIAN_LITTLE,
		  stream,
		  &error ) );

		ESEDB_TEST_TOOLS_EXPORT_HANDLE_ASSERT_ERROR(
		 byte_order_functions[ function_index ](
		  record,
		  0,
		  _BYTE_STREAM_ENDIAN_LITTLE,
		  NULL,
		  &error ) );
	}
	for( function_index = 0;
	     function_index < 5;
	     function_index++ )
	{
		ESEDB_TEST_TOOLS_EXPORT_HANDLE_ASSERT_ERROR(
		 data_functions[ function_index ](
		  record,
		  -1,
		  stream,
		  &error ) );
	}
	ESEDB_TEST_TOOLS_EXPORT_HANDLE_ASSERT_ERROR(
	 windows_search_export_record_value_64bit(
	  record,
	  -1,
	  _BYTE_STREAM_ENDIAN_LITTLE,
	  0,
	  stream,
	  &error ) );

	ESEDB_TEST_TOOLS_EXPORT_HANDLE_ASSERT_ERROR(
	 windows_search_export_record_value_compressed_string(
	  record,
	  -1,
	  1252,
	  stream,
	  NULL,
	  &error ) );

	ESEDB_TEST_TOOLS_EXPORT_HANDLE_ASSERT_ERROR(
	 windows_search_export_record_value_compressed_string(
	  record,
	  0,
	  1252,
	  NULL,
	  NULL,
	  &error ) );

	/* Value 7 is binary data of 2 bytes, which is not the size of a 32-bit value
	 */
	ESEDB_TEST_TOOLS_EXPORT_HANDLE_ASSERT_ERROR(
	 exchange_export_record_value_32bit(
	  record,
	  7,
	  _BYTE_STREAM_ENDIAN_LITTLE,
	  stream,
	  &error ) );

	result = esedb_test_tools_export_handle_close_record(
	          &file_io_handle,
	          &file,
	          &table,
	          &record,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = file_stream_close(
	          stream );

	stream = NULL;

	ESEDB_TEST_ASSERT_EQUAL_INT(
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
	esedb_test_tools_export_handle_close_record(
	 &file_io_handle,
	 &file,
	 &table,
	 &record,
	 NULL );

	if( stream != NULL )
	{
		file_stream_close(
		 stream );
	}
	return( 0 );
}

/* Exports a table of the database image to the export directory
 * Returns the result of export_handle_export_table
 */
int esedb_test_tools_export_handle_export_main_table(
     export_handle_t *export_handle,
     libesedb_table_t *table,
     libcerror_error_t **error )
{
	return( export_handle_export_table(
	         export_handle,
	         DATABASE_TYPE_UNKNOWN,
	         table,
	         0,
	         _SYSTEM_STRING( "Main" ),
	         4,
	         export_handle->items_export_path,
	         export_handle->items_export_path_size - 1,
	         NULL,
	         error ) );
}

/* Tests exporting over existing files and with tables and indexes that cannot be read
 * Returns 1 if successful or 0 if not
 */
int esedb_test_tools_export_handle_export_table_states(
     void )
{
	export_handle_t *export_handle                = NULL;
	libbfio_handle_t *file_io_handle              = NULL;
	libcerror_error_t *error                      = NULL;
	libesedb_index_t *index                       = NULL;
	libesedb_internal_index_t *internal_index     = NULL;
	libesedb_internal_table_t *internal_table     = NULL;
	libesedb_page_tree_t *page_tree               = NULL;
	libesedb_table_definition_t *table_definition = NULL;
	libesedb_table_t *table                       = NULL;
	FILE *notify_stream                           = NULL;
	int result                                    = 0;

	esedb_test_tools_export_handle_cleanup_export_directory();

	result = esedb_test_database_image_build(
	          esedb_test_tools_export_handle_database_image,
	          sizeof( esedb_test_tools_export_handle_database_image ),
	          4096,
	          0x11 );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = esedb_test_open_file_io_handle(
	          &file_io_handle,
	          esedb_test_tools_export_handle_database_image,
	          sizeof( esedb_test_tools_export_handle_database_image ),
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = export_handle_initialize(
	          &export_handle,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	notify_stream = tmpfile();

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "notify_stream",
	 notify_stream );

	export_handle->notify_stream = notify_stream;

	result = export_handle_set_target_path(
	          export_handle,
	          _SYSTEM_STRING( "_esedb_test_image" ),
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = export_handle_create_items_export_path(
	          export_handle,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	result = libcpath_path_make_directory_wide(
	          export_handle->items_export_path,
	          &error );
#else
	result = libcpath_path_make_directory(
	          export_handle->items_export_path,
	          &error );
#endif
	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libesedb_file_open_file_io_handle(
	          export_handle->input_file,
	          file_io_handle,
	          LIBESEDB_OPEN_READ,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libesedb_file_get_table(
	          export_handle->input_file,
	          0,
	          &table,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = esedb_test_tools_export_handle_export_main_table(
	          export_handle,
	          table,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* An existing file is not overwritten
	 */
	result = esedb_test_tools_export_handle_export_main_table(
	          export_handle,
	          table,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );
	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	internal_table = (libesedb_internal_table_t *) table;

	remove(
	 "_esedb_test_image.export/Main.0" );

	table_definition                 = internal_table->table_definition;
	internal_table->table_definition = NULL;

	result = esedb_test_tools_export_handle_export_main_table(
	          export_handle,
	          table,
	          &error );

	internal_table->table_definition = table_definition;

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	remove(
	 "_esedb_test_image.export/Main.0" );

	page_tree                       = internal_table->table_page_tree;
	internal_table->table_page_tree = NULL;

	result = esedb_test_tools_export_handle_export_main_table(
	          export_handle,
	          table,
	          &error );

	internal_table->table_page_tree = page_tree;

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libesedb_table_get_index(
	          table,
	          1,
	          &index,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	internal_index = (libesedb_internal_index_t *) index;

	page_tree                       = internal_index->index_page_tree;
	internal_index->index_page_tree = NULL;

	result = export_handle_export_index(
	          export_handle,
	          index,
	          1,
	          _SYSTEM_STRING( "ByIdAgain" ),
	          9,
	          export_handle->items_export_path,
	          export_handle->items_export_path_size - 1,
	          NULL,
	          &error );

	internal_index->index_page_tree = page_tree;

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	remove(
	 "_esedb_test_image.export/ByIdAgain.1" );

	result = export_handle_export_index(
	          export_handle,
	          index,
	          1,
	          _SYSTEM_STRING( "ByIdAgain" ),
	          9,
	          export_handle->items_export_path,
	          export_handle->items_export_path_size - 1,
	          NULL,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = export_handle_export_index(
	          export_handle,
	          index,
	          1,
	          _SYSTEM_STRING( "ByIdAgain" ),
	          9,
	          export_handle->items_export_path,
	          export_handle->items_export_path_size - 1,
	          NULL,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );
	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_export_indexes(
	          export_handle,
	          table,
	          _SYSTEM_STRING( "Main" ),
	          4,
	          export_handle->items_export_path,
	          export_handle->items_export_path_size - 1,
	          NULL,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* The indexes are skipped if the index directory already exists
	 */
	result = export_handle_export_indexes(
	          export_handle,
	          table,
	          _SYSTEM_STRING( "Main" ),
	          4,
	          export_handle->items_export_path,
	          export_handle->items_export_path_size - 1,
	          NULL,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );
	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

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

	result = libesedb_file_close(
	          export_handle->input_file,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = file_stream_close(
	          notify_stream );

	notify_stream = NULL;

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = export_handle_free(
	          &export_handle,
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

	esedb_test_tools_export_handle_cleanup_export_directory();

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( index != NULL )
	{
		libesedb_index_free(
		 &index,
		 NULL );
	}
	if( table != NULL )
	{
		libesedb_table_free(
		 &table,
		 NULL );
	}
	if( export_handle != NULL )
	{
		export_handle_free(
		 &export_handle,
		 NULL );
	}
	if( notify_stream != NULL )
	{
		file_stream_close(
		 notify_stream );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	esedb_test_tools_export_handle_cleanup_export_directory();

	return( 0 );
}

/* Tests the export of tables with verbose output, empty names and failing file closes
 * Returns 1 if successful or 0 if not
 */
int esedb_test_tools_export_handle_export_special_tables(
     void )
{
	esedb_test_database_image_column_t unnamed_column = { "", 9, 0, "\x01", 1 };

	esedb_test_tools_export_handle_table_t *table = NULL;
	FILE *verbose_stream                          = NULL;
	int number_of_tables                          = 0;
	int result                                    = 0;
	int table_index                               = 0;

#if defined( ESEDB_TEST_FUNCTION_HOOKS )
	int attempt           = 0;
	int failure_triggered = 0;
#endif

	number_of_tables = (int) ( sizeof( esedb_test_tools_export_handle_tables ) / sizeof( esedb_test_tools_export_handle_table_t ) );

	verbose_stream = tmpfile();

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "verbose_stream",
	 verbose_stream );

	libcnotify_stream_set(
	 verbose_stream,
	 NULL );
	libcnotify_verbose_set(
	 1 );

	for( table_index = 0;
	     table_index < number_of_tables;
	     table_index++ )
	{
		table = &( esedb_test_tools_export_handle_tables[ table_index ] );

		result = esedb_test_tools_export_handle_export_single_table(
		          table->name,
		          table->columns,
		          table->number_of_columns,
		          table->long_value_data,
		          table->long_value_data_size,
		          NULL,
		          0 );

		ESEDB_TEST_ASSERT_EQUAL_INT(
		 table->name,
		 result,
		 1 );
	}
	libcnotify_verbose_set(
	 0 );
	libcnotify_stream_set(
	 NULL,
	 NULL );

	result = file_stream_close(
	          verbose_stream );

	verbose_stream = NULL;

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* A table without a name cannot be exported
	 */
	result = esedb_test_tools_export_handle_export_single_table(
	          "",
	          &unnamed_column,
	          1,
	          NULL,
	          0,
	          NULL,
	          0 );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

#if defined( ESEDB_TEST_FUNCTION_HOOKS )

	for( table_index = 0;
	     table_index < number_of_tables;
	     table_index++ )
	{
		table = &( esedb_test_tools_export_handle_tables[ table_index ] );

		for( attempt = 0;
		     attempt < 100;
		     attempt++ )
		{
			result = esedb_test_tools_export_handle_export_single_table(
			          table->name,
			          table->columns,
			          table->number_of_columns,
			          table->long_value_data,
			          table->long_value_data_size,
			          &esedb_test_fclose_attempts_before_fail,
			          attempt );

			failure_triggered                      = ( esedb_test_fclose_attempts_before_fail == -1 );
			esedb_test_fclose_attempts_before_fail = -1;

			if( failure_triggered == 0 )
			{
				break;
			}
			ESEDB_TEST_ASSERT_EQUAL_INT(
			 table->name,
			 result,
			 -1 );
		}
		ESEDB_TEST_ASSERT_LESS_THAN_INT(
		 "attempt",
		 attempt,
		 100 );
	}
#endif /* defined( ESEDB_TEST_FUNCTION_HOOKS ) */

	esedb_test_tools_export_handle_cleanup_export_directory();

	return( 1 );

on_error:
	libcnotify_verbose_set(
	 0 );
	libcnotify_stream_set(
	 NULL,
	 NULL );

#if defined( ESEDB_TEST_FUNCTION_HOOKS )
	esedb_test_fclose_attempts_before_fail = -1;
#endif
	if( verbose_stream != NULL )
	{
		file_stream_close(
		 verbose_stream );
	}
	esedb_test_tools_export_handle_cleanup_export_directory();

	return( 0 );
}

/* Tests the export_get_compressed_long_value_data function with a long value without data segments
 * and with a long value that cannot be read
 * Returns 1 if successful or 0 if not
 */
int esedb_test_tools_export_handle_get_long_value_data(
     void )
{
	esedb_test_database_image_column_t long_value_column = { "Value", 11, 5, "\x01\x00\x00\x00", 4 };

	libbfio_handle_t *file_io_handle    = NULL;
	libcerror_error_t *error            = NULL;
	libesedb_file_t *file               = NULL;
	libesedb_long_value_t *long_value   = NULL;
	libesedb_record_t *record           = NULL;
	libesedb_table_t *table             = NULL;
	libfdata_list_t *data_segments_list = NULL;
	uint8_t *long_value_data            = NULL;
	size_t long_value_data_size         = 7;
	int result                          = 0;

	result = esedb_test_tools_export_handle_open_record(
	          "Generic",
	          &long_value_column,
	          1,
	          (const uint8_t *) "",
	          0,
	          &file_io_handle,
	          &file,
	          &table,
	          &record,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libesedb_record_get_long_value(
	          record,
	          0,
	          &long_value,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = export_get_compressed_long_value_data(
	          long_value,
	          &long_value_data,
	          &long_value_data_size,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );
	ESEDB_TEST_ASSERT_IS_NULL(
	 "long_value_data",
	 long_value_data );
	ESEDB_TEST_ASSERT_EQUAL_SIZE(
	 "long_value_data_size",
	 long_value_data_size,
	 (size_t) 0 );

	data_segments_list = ( (libesedb_internal_long_value_t *) long_value )->data_segments_list;

	( (libesedb_internal_long_value_t *) long_value )->data_segments_list = NULL;

	result = export_get_compressed_long_value_data(
	          long_value,
	          &long_value_data,
	          &long_value_data_size,
	          &error );

	( (libesedb_internal_long_value_t *) long_value )->data_segments_list = data_segments_list;

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	ESEDB_TEST_ASSERT_IS_NULL(
	 "long_value_data",
	 long_value_data );
	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libesedb_long_value_free(
	          &long_value,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = esedb_test_tools_export_handle_close_record(
	          &file_io_handle,
	          &file,
	          &table,
	          &record,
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
	if( long_value != NULL )
	{
		libesedb_long_value_free(
		 &long_value,
		 NULL );
	}
	esedb_test_tools_export_handle_close_record(
	 &file_io_handle,
	 &file,
	 &table,
	 &record,
	 NULL );

	return( 0 );
}

/* Tests the export_handle_export_table function with a synthetic table
 * Returns 1 if successful or 0 if not
 */
int esedb_test_tools_export_handle_export_table_functional(
     void )
{
	uint8_t image_data[ 16384 ];

	export_handle_t *export_handle                          = NULL;
	libesedb_catalog_definition_t *index_catalog_definition = NULL;
	libesedb_index_t *index                                 = NULL;
	libesedb_io_handle_t *io_handle                         = NULL;
	libcerror_error_t *error                                = NULL;
	libesedb_table_t *table                                 = NULL;
	libesedb_table_definition_t *table_definition           = NULL;
	libbfio_handle_t *file_io_handle                        = NULL;
	uint8_t *index_name_data                                = NULL;
	void *memory_copy_result                                = NULL;
	int result                                              = 0;

#if defined( HAVE_ESEDB_TEST_MEMORY )
	int number_of_malloc_fail_tests = 5;
	int test_number                 = 0;
#endif

	/* Build the synthetic table image and test the regular cases
	 */
	if( esedb_test_record_build_image(
	     image_data ) == 0 )
	{
		goto on_error;
	}
	result = libesedb_io_handle_initialize(
	          &io_handle,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "io_handle",
	 io_handle );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	io_handle->format_version  = 0x00000620;
	io_handle->format_revision = 0x0000000c;
	io_handle->page_size       = 4096;

	result = libesedb_io_handle_set_pages_data_range(
	          io_handle,
	          16384,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = esedb_test_open_file_io_handle(
	          &file_io_handle,
	          image_data,
	          16384,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = esedb_test_record_build_table_definition(
	          &table_definition,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = esedb_test_record_set_default_column_names(
	          table_definition,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Create an index catalog definition with a name so that the index
	 * export paths are exercised
	 */
	result = libesedb_catalog_definition_initialize(
	          &index_catalog_definition,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "index_catalog_definition",
	 index_catalog_definition );

	index_catalog_definition->type                    = LIBESEDB_CATALOG_DEFINITION_TYPE_INDEX;
	index_catalog_definition->identifier              = 3;
	index_catalog_definition->father_data_page_number = 1;

	index_name_data = (uint8_t *) memory_allocate(
	                               sizeof( uint8_t ) * 5 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "index_name_data",
	 index_name_data );

	memory_copy_result = memory_copy(
	                      index_name_data,
	                      "index",
	                      5 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "memory_copy_result",
	 memory_copy_result );

	index_catalog_definition->name      = index_name_data;
	index_catalog_definition->name_size = 5;

	index_name_data = NULL;

	result = libesedb_table_definition_append_index_catalog_definition(
	          table_definition,
	          index_catalog_definition,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	index_catalog_definition = NULL;

	result = libesedb_table_initialize(
	          &table,
	          file_io_handle,
	          io_handle,
	          table_definition,
	          NULL,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "table",
	 table );

	result = export_handle_initialize(
	          &export_handle,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "export_handle",
	 export_handle );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	esedb_test_tools_export_handle_cleanup_export_directory();

	result = libcfile_file_exists(
	          "_esedb_test_export",
	          &error );

	ESEDB_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	if( result == 0 )
	{
		result = libcpath_path_make_directory(
		          "_esedb_test_export",
		          &error );

		ESEDB_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		ESEDB_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}

	/* Test the generic record export (unknown database type)
	 */
	result = export_handle_export_table(
	          export_handle,
	          DATABASE_TYPE_UNKNOWN,
	          table,
	          0,
	          _SYSTEM_STRING( "table" ),
	          5,
	          _SYSTEM_STRING( "_esedb_test_export" ),
	          18,
	          NULL,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test the Exchange database type table names
	 */
	result = export_handle_export_table(
	          export_handle,
	          DATABASE_TYPE_EXCHANGE,
	          table,
	          0,
	          _SYSTEM_STRING( "Msg" ),
	          3,
	          _SYSTEM_STRING( "_esedb_test_export" ),
	          18,
	          NULL,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_export_table(
	          export_handle,
	          DATABASE_TYPE_EXCHANGE,
	          table,
	          0,
	          _SYSTEM_STRING( "Global" ),
	          6,
	          _SYSTEM_STRING( "_esedb_test_export" ),
	          18,
	          NULL,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_export_table(
	          export_handle,
	          DATABASE_TYPE_EXCHANGE,
	          table,
	          0,
	          _SYSTEM_STRING( "Folders" ),
	          7,
	          _SYSTEM_STRING( "_esedb_test_export" ),
	          18,
	          NULL,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_export_table(
	          export_handle,
	          DATABASE_TYPE_EXCHANGE,
	          table,
	          0,
	          _SYSTEM_STRING( "Mailbox" ),
	          7,
	          _SYSTEM_STRING( "_esedb_test_export" ),
	          18,
	          NULL,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_export_table(
	          export_handle,
	          DATABASE_TYPE_EXCHANGE,
	          table,
	          0,
	          _SYSTEM_STRING( "PerUserRead" ),
	          11,
	          _SYSTEM_STRING( "_esedb_test_export" ),
	          18,
	          NULL,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test the SRUM database type table name (GUID format)
	 */
	result = export_handle_export_table(
	          export_handle,
	          DATABASE_TYPE_SRUM,
	          table,
	          0,
	          _SYSTEM_STRING( "{01234567-89ab-cdef-0123-456789abcdef}" ),
	          38,
	          _SYSTEM_STRING( "_esedb_test_export" ),
	          18,
	          NULL,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test the WebCache database type table names
	 */
	result = export_handle_export_table(
	          export_handle,
	          DATABASE_TYPE_WEBCACHE,
	          table,
	          0,
	          _SYSTEM_STRING( "Containers" ),
	          10,
	          _SYSTEM_STRING( "_esedb_test_export" ),
	          18,
	          NULL,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_export_table(
	          export_handle,
	          DATABASE_TYPE_WEBCACHE,
	          table,
	          0,
	          _SYSTEM_STRING( "Container_1" ),
	          11,
	          _SYSTEM_STRING( "_esedb_test_export" ),
	          18,
	          NULL,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test the Windows Search database type table names
	 */
	result = export_handle_export_table(
	          export_handle,
	          DATABASE_TYPE_WINDOWS_SEARCH,
	          table,
	          0,
	          _SYSTEM_STRING( "SystemIndex_0A" ),
	          14,
	          _SYSTEM_STRING( "_esedb_test_export" ),
	          18,
	          NULL,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_export_table(
	          export_handle,
	          DATABASE_TYPE_WINDOWS_SEARCH,
	          table,
	          0,
	          _SYSTEM_STRING( "SystemIndex_Gthr" ),
	          16,
	          _SYSTEM_STRING( "_esedb_test_export" ),
	          18,
	          NULL,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test the Windows Security database type table names
	 */
	result = export_handle_export_table(
	          export_handle,
	          DATABASE_TYPE_WINDOWS_SECURITY,
	          table,
	          0,
	          _SYSTEM_STRING( "SmTblSection" ),
	          12,
	          _SYSTEM_STRING( "_esedb_test_export" ),
	          18,
	          NULL,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_export_table(
	          export_handle,
	          DATABASE_TYPE_WINDOWS_SECURITY,
	          table,
	          0,
	          _SYSTEM_STRING( "SmTblVersion" ),
	          12,
	          _SYSTEM_STRING( "_esedb_test_export" ),
	          18,
	          NULL,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test the export of the table indexes (export mode all)
	 */
	result = export_handle_set_export_mode(
	          export_handle,
	          _SYSTEM_STRING( "all" ),
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_export_table(
	          export_handle,
	          DATABASE_TYPE_UNKNOWN,
	          table,
	          0,
	          _SYSTEM_STRING( "indexes" ),
	          7,
	          _SYSTEM_STRING( "_esedb_test_export" ),
	          18,
	          NULL,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test the export of a table that already exists (skip case)
	 */
	result = export_handle_export_table(
	          export_handle,
	          DATABASE_TYPE_UNKNOWN,
	          table,
	          0,
	          _SYSTEM_STRING( "indexes" ),
	          7,
	          _SYSTEM_STRING( "_esedb_test_export" ),
	          18,
	          NULL,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test skipping existing indexes directory and index file, plus abort and malloc fail paths
	 */
	result = export_handle_export_indexes(
	          export_handle,
	          table,
	          _SYSTEM_STRING( "indexes" ),
	          7,
	          _SYSTEM_STRING( "_esedb_test_export" ),
	          18,
	          NULL,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libesedb_table_get_index(
	          table,
	          0,
	          &index,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = export_handle_export_index(
	          export_handle,
	          index,
	          0,
	          _SYSTEM_STRING( "index" ),
	          5,
	          _SYSTEM_STRING( "_esedb_test_export" ),
	          18,
	          NULL,
	          &error );

	if( result == -1 )
	{
		ESEDB_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
	else
	{
		ESEDB_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );
	}
	result = export_handle_export_index(
	          export_handle,
	          index,
	          0,
	          _SYSTEM_STRING( "index" ),
	          5,
	          _SYSTEM_STRING( "_esedb_test_export" ),
	          18,
	          NULL,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

#if defined( HAVE_ESEDB_TEST_MEMORY )
	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		esedb_test_malloc_attempts_before_fail = test_number;

		result = export_handle_export_indexes(
		          export_handle,
		          table,
		          _SYSTEM_STRING( "indexes_fail" ),
		          12,
		          _SYSTEM_STRING( "_esedb_test_export" ),
		          18,
		          NULL,
		          &error );

		if( esedb_test_malloc_attempts_before_fail != -1 )
		{
			esedb_test_malloc_attempts_before_fail = -1;

			if( error != NULL )
			{
				libcerror_error_free(
				 &error );
			}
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

			libcerror_error_free(
			 &error );
		}
	}
	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		esedb_test_malloc_attempts_before_fail = test_number;

		result = export_handle_export_index(
		          export_handle,
		          index,
		          0,
		          _SYSTEM_STRING( "index_fail" ),
		          10,
		          _SYSTEM_STRING( "_esedb_test_export" ),
		          18,
		          NULL,
		          &error );

		if( esedb_test_malloc_attempts_before_fail != -1 )
		{
			esedb_test_malloc_attempts_before_fail = -1;

			if( error != NULL )
			{
				libcerror_error_free(
				 &error );
			}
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

			libcerror_error_free(
			 &error );
		}
	}
	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		esedb_test_malloc_attempts_before_fail = test_number;

		result = export_handle_export_table(
		          export_handle,
		          DATABASE_TYPE_UNKNOWN,
		          table,
		          0,
		          _SYSTEM_STRING( "table_fail" ),
		          10,
		          _SYSTEM_STRING( "_esedb_test_export" ),
		          18,
		          NULL,
		          &error );

		if( esedb_test_malloc_attempts_before_fail != -1 )
		{
			esedb_test_malloc_attempts_before_fail = -1;

			if( error != NULL )
			{
				libcerror_error_free(
				 &error );
			}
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

			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( HAVE_ESEDB_TEST_MEMORY ) */

	result = libesedb_index_free(
	          &index,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	export_handle->abort = 1;

	result = export_handle_export_table(
	          export_handle,
	          DATABASE_TYPE_UNKNOWN,
	          table,
	          0,
	          _SYSTEM_STRING( "aborted" ),
	          7,
	          _SYSTEM_STRING( "_esedb_test_export" ),
	          18,
	          NULL,
	          &error );

	export_handle->abort = 0;

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test error cases
	 */
	result = export_handle_export_table(
	          export_handle,
	          DATABASE_TYPE_UNKNOWN,
	          table,
	          0,
	          _SYSTEM_STRING( "missing" ),
	          7,
	          _SYSTEM_STRING( "_esedb_test_export_missing" ),
	          26,
	          NULL,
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

	/* Clean up
	 */
	esedb_test_tools_export_handle_cleanup_export_directory();

	result = libcfile_file_exists(
	          "_esedb_test_export",
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_free(
	          &export_handle,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "export_handle",
	 export_handle );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libesedb_table_free(
	          &table,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "table",
	 table );

	result = libesedb_table_definition_free(
	          &table_definition,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "table_definition",
	 table_definition );

	result = libesedb_io_handle_free(
	          &io_handle,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "io_handle",
	 io_handle );

	result = libbfio_handle_free(
	          &file_io_handle,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "file_io_handle",
	 file_io_handle );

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
	if( export_handle != NULL )
	{
		export_handle_free(
		 &export_handle,
		 NULL );
	}
	if( index != NULL )
	{
		libesedb_index_free(
		 &index,
		 NULL );
	}
	if( table != NULL )
	{
		libesedb_table_free(
		 &table,
		 NULL );
	}
	if( table_definition != NULL )
	{
		libesedb_table_definition_free(
		 &table_definition,
		 NULL );
	}
	if( index_name_data != NULL )
	{
		memory_free(
		 index_name_data );
	}
	if( index_catalog_definition != NULL )
	{
		libesedb_catalog_definition_free(
		 &index_catalog_definition,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	if( io_handle != NULL )
	{
		libesedb_io_handle_free(
		 &io_handle,
		 NULL );
	}
	esedb_test_tools_export_handle_cleanup_export_directory();

	return( 0 );
}
#endif /* defined( __GNUC__ ) && !defined( LIBESEDB_DLL_IMPORT ) */

/* Tests the export_handle_set_export_path function with boundary values
 * Returns 1 if successful or 0 if not
 */
int esedb_test_tools_export_handle_set_export_path_limits(
      void )
{
	export_handle_t *export_handle  = NULL;
	libcerror_error_t *error        = NULL;
	system_character_t *export_path = NULL;
	size_t export_path_size         = 0;
	int result                      = 0;

#if defined( HAVE_ESEDB_TEST_MEMORY )
	int number_of_malloc_fail_tests = 1;
	int test_number                 = 0;
#endif

	/* Test error cases
	 */
	result = export_handle_initialize(
	          &export_handle,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "export_handle",
	 export_handle );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_set_export_path(
	          export_handle,
	          _SYSTEM_STRING( "." ),
	          (size_t) SSIZE_MAX + 1,
	          _SYSTEM_STRING( ".export" ),
	          7,
	          &export_path,
	          &export_path_size,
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

	result = export_handle_set_export_path(
	          export_handle,
	          _SYSTEM_STRING( "." ),
	          1,
	          _SYSTEM_STRING( ".export" ),
	          (size_t) SSIZE_MAX + 1,
	          &export_path,
	          &export_path_size,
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

#if defined( HAVE_ESEDB_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test export_handle_set_export_path with malloc failing
		 */
		esedb_test_malloc_attempts_before_fail = test_number;

		result = export_handle_set_export_path(
		          export_handle,
		          _SYSTEM_STRING( "." ),
		          1,
		          _SYSTEM_STRING( ".export" ),
		          7,
		          &export_path,
		          &export_path_size,
		          &error );

		if( esedb_test_malloc_attempts_before_fail != -1 )
		{
			esedb_test_malloc_attempts_before_fail = -1;

			if( export_path != NULL )
			{
				memory_free(
				 export_path );

				export_path      = NULL;
				export_path_size = 0;
			}
		}
		else
		{
			ESEDB_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			ESEDB_TEST_ASSERT_IS_NULL(
			 "export_path",
			 export_path );

			ESEDB_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( HAVE_ESEDB_TEST_MEMORY ) */

	/* Test regular case
	 */
	result = export_handle_set_export_path(
	          export_handle,
	          _SYSTEM_STRING( "." ),
	          1,
	          _SYSTEM_STRING( ".export" ),
	          7,
	          &export_path,
	          &export_path_size,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "export_path",
	 export_path );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test overwriting an existing export path
	 */
	result = export_handle_set_export_path(
	          export_handle,
	          _SYSTEM_STRING( "test" ),
	          4,
	          _SYSTEM_STRING( ".export" ),
	          7,
	          &export_path,
	          &export_path_size,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "export_path",
	 export_path );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	memory_free(
	 export_path );

	export_path      = NULL;
	export_path_size = 0;

	/* Clean up
	 */
	result = export_handle_free(
	          &export_handle,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "export_handle",
	 export_handle );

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
	if( export_path != NULL )
	{
		memory_free(
		 export_path );
	}
	if( export_handle != NULL )
	{
		export_handle_free(
		 &export_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the export_handle_create_item_filename function with boundary values
 * Returns 1 if successful or 0 if not
 */
int esedb_test_tools_export_handle_create_item_filename_limits(
      void )
{
	export_handle_t *export_handle    = NULL;
	libcerror_error_t *error          = NULL;
	system_character_t *item_filename = NULL;
	size_t item_filename_size         = 0;
	int result                        = 0;

#if defined( HAVE_ESEDB_TEST_MEMORY )
	int number_of_malloc_fail_tests   = 1;
	int test_number                   = 0;
#endif

	/* Test error cases
	 */
	result = export_handle_initialize(
	          &export_handle,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "export_handle",
	 export_handle );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_create_item_filename(
	          export_handle,
	          -1,
	          _SYSTEM_STRING( "item" ),
	          4,
	          &item_filename,
	          &item_filename_size,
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

#if defined( HAVE_ESEDB_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test export_handle_create_item_filename with malloc failing
		 */
		esedb_test_malloc_attempts_before_fail = test_number;

		result = export_handle_create_item_filename(
		          export_handle,
		          0,
		          _SYSTEM_STRING( "item" ),
		          4,
		          &item_filename,
		          &item_filename_size,
		          &error );

		if( esedb_test_malloc_attempts_before_fail != -1 )
		{
			esedb_test_malloc_attempts_before_fail = -1;

			if( item_filename != NULL )
			{
				memory_free(
				 item_filename );

				item_filename     = NULL;
				item_filename_size = 0;
			}
		}
		else
		{
			ESEDB_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			ESEDB_TEST_ASSERT_IS_NULL(
			 "item_filename",
			 item_filename );

			ESEDB_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( HAVE_ESEDB_TEST_MEMORY ) */

	/* Test regular case
	 */
	result = export_handle_create_item_filename(
	          export_handle,
	          0,
	          _SYSTEM_STRING( "item" ),
	          4,
	          &item_filename,
	          &item_filename_size,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "item_filename",
	 item_filename );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	memory_free(
	 item_filename );

	item_filename     = NULL;
	item_filename_size = 0;

	/* Clean up
	 */
	result = export_handle_free(
	          &export_handle,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "export_handle",
	 export_handle );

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
	if( item_filename != NULL )
	{
		memory_free(
		 item_filename );
	}
	if( export_handle != NULL )
	{
		export_handle_free(
		 &export_handle,
		 NULL );
	}
	return( 0 );
}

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
	ESEDB_TEST_UNREFERENCED_PARAMETER( argc )
	ESEDB_TEST_UNREFERENCED_PARAMETER( argv )

	ESEDB_TEST_RUN(
	 "export_handle_initialize",
	 esedb_test_tools_export_handle_initialize );

	ESEDB_TEST_RUN(
	 "export_handle_free",
	 esedb_test_tools_export_handle_free );

	ESEDB_TEST_RUN(
	 "export_handle_signal_abort",
	 esedb_test_tools_export_handle_signal_abort );

	ESEDB_TEST_RUN(
	 "export_handle_set_export_mode",
	 esedb_test_tools_export_handle_set_export_mode );

	ESEDB_TEST_RUN(
	 "export_handle_set_ascii_codepage",
	 esedb_test_tools_export_handle_set_ascii_codepage );

	ESEDB_TEST_RUN(
	 "export_handle_set_target_path",
	 esedb_test_tools_export_handle_set_target_path );

	ESEDB_TEST_RUN(
	 "export_handle_set_export_path",
	 esedb_test_tools_export_handle_set_export_path );

	ESEDB_TEST_RUN(
	 "export_handle_set_export_path_limits",
	 esedb_test_tools_export_handle_set_export_path_limits );

	ESEDB_TEST_RUN(
	 "export_handle_create_items_export_path",
	 esedb_test_tools_export_handle_create_items_export_path );

	ESEDB_TEST_RUN(
	 "export_handle_open_close",
	 esedb_test_tools_export_handle_open_close );

	ESEDB_TEST_RUN(
	 "export_handle_create_item_filename",
	 esedb_test_tools_export_handle_create_item_filename );

	ESEDB_TEST_RUN(
	 "export_handle_create_item_filename_limits",
	 esedb_test_tools_export_handle_create_item_filename_limits );

	ESEDB_TEST_RUN(
	 "export_handle_create_text_item_file",
	 esedb_test_tools_export_handle_create_text_item_file );

	ESEDB_TEST_RUN(
	 "export_handle_export_table",
	 esedb_test_tools_export_handle_export_table );

#if defined( __GNUC__ ) && !defined( LIBESEDB_DLL_IMPORT )
	ESEDB_TEST_RUN(
	 "export_handle_export_table_functional",
	 esedb_test_tools_export_handle_export_table_functional );

	ESEDB_TEST_RUN(
	 "export_handle_export_file with database image",
	 esedb_test_tools_export_handle_export_file_image );

	ESEDB_TEST_RUN(
	 "export_handle_export_file with database types",
	 esedb_test_tools_export_handle_export_database_types );

	ESEDB_TEST_RUN(
	 "record export functions with records that cannot be read",
	 esedb_test_tools_export_handle_export_broken_records );

	ESEDB_TEST_RUN(
	 "value export functions with a value that cannot be read",
	 esedb_test_tools_export_handle_export_invalid_values );

	ESEDB_TEST_RUN(
	 "export_handle_export_table with existing files and unreadable tables",
	 esedb_test_tools_export_handle_export_table_states );

	ESEDB_TEST_RUN(
	 "export_handle_export_file with verbose output and failing file close",
	 esedb_test_tools_export_handle_export_special_tables );

	ESEDB_TEST_RUN(
	 "export_get_compressed_long_value_data",
	 esedb_test_tools_export_handle_get_long_value_data );
#endif

	ESEDB_TEST_RUN(
	 "export_handle_export_indexes",
	 esedb_test_tools_export_handle_export_indexes );

	ESEDB_TEST_RUN(
	 "export_handle_export_index",
	 esedb_test_tools_export_handle_export_index );

	ESEDB_TEST_RUN(
	 "export_handle_export_record",
	 esedb_test_tools_export_handle_export_record );

	ESEDB_TEST_RUN(
	 "export_handle_export_file",
	 esedb_test_tools_export_handle_export_file );

	ESEDB_TEST_RUN(
	 "export_handle_free_table_name",
	 esedb_test_tools_export_handle_free_table_name );

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
