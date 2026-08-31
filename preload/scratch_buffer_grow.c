/* Implementation of the scratch_buffer helper functions.
 *
 * On glibc these are provided by the C library; this file supplies
 * them for other platforms (e.g. macOS) so that the vendored glob.c
 * links everywhere.
 *
 * Modeled on glibc's malloc/scratch_buffer_grow.c:
 *   SPDX-FileCopyrightText: Copyright (C) 2015-2025 Free Software Foundation, Inc.
 *   SPDX-License-Identifier: LGPL-2.1-or-later
 */

#include <errno.h>
#include <string.h>
#include <limits.h>

#include "scratch_buffer.h"

#ifndef __set_errno
# define __set_errno(val) (errno = (val))
#endif

bool
__libc_scratch_buffer_grow (struct scratch_buffer *buffer)
{
  void *new_ptr;
  size_t new_length = buffer->length * 2;

  /* Discard old buffer.  */
  scratch_buffer_free (buffer);

  /* Check for overflow.  */
  if (new_length >= buffer->length)
    new_ptr = malloc (new_length);
  else
    {
      __set_errno (ENOMEM);
      new_ptr = NULL;
    }

  if (new_ptr == NULL)
    {
      /* Buffer must remain valid to free.  */
      scratch_buffer_init (buffer);
      return false;
    }

  /* Install new heap-based buffer.  */
  buffer->data = new_ptr;
  buffer->length = new_length;
  return true;
}

bool
__libc_scratch_buffer_grow_preserve (struct scratch_buffer *buffer)
{
  size_t new_length = 2 * buffer->length;
  void *new_ptr;

  if (buffer->length == 0)
    return __libc_scratch_buffer_grow (buffer);

  /* Grow the buffer and copy over the contents.  */
  if (new_length >= buffer->length)
    new_ptr = malloc (new_length);
  else
    {
      __set_errno (ENOMEM);
      new_ptr = NULL;
    }

  if (new_ptr == NULL)
    return false;

  memcpy (new_ptr, buffer->data, buffer->length);
  scratch_buffer_free (buffer);
  buffer->data = new_ptr;
  buffer->length = new_length;
  return true;
}

bool
__libc_scratch_buffer_set_array_size (struct scratch_buffer *buffer,
				      size_t nelem, size_t size)
{
  size_t new_length = nelem * size;
  void *new_ptr;

  /* Bail out on overflow.  */
  if (nelem != 0 && new_length / nelem != size)
    {
      __set_errno (ENOMEM);
      return false;
    }

  /* Already large enough.  */
  if (new_length <= buffer->length)
    return true;

  new_ptr = malloc (new_length);
  if (new_ptr == NULL)
    return false;

  memcpy (new_ptr, buffer->data, buffer->length);
  scratch_buffer_free (buffer);
  buffer->data = new_ptr;
  buffer->length = new_length;
  return true;
}
