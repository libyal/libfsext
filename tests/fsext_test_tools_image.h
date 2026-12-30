/*
 * Synthetic ext4 test image generator for tools tests
 *
 * Copyright (C) 2010-2026, Joachim Metz <joachim.metz@gmail.com>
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

#if !defined( _FSEXT_TEST_TOOLS_IMAGE_H )
#define _FSEXT_TEST_TOOLS_IMAGE_H

#include <common.h>
#include <types.h>

#if defined( __cplusplus )
extern "C" {
#endif

#define FSEXT_TEST_TOOLS_IMAGE_SIZE	16384

uint8_t *fsext_test_tools_generate_ext4_image(
          void );

int fsext_test_tools_write_ext4_image_file(
     const char *filename );

#if defined( __cplusplus )
}
#endif

#endif /* !defined( _FSEXT_TEST_TOOLS_IMAGE_H ) */
