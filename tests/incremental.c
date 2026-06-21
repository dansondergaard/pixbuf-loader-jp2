/* GdkPixbuf library - JPEG2000 Image Loader
 *
 * Copyright © 2020 Nichlas Severinsen
 *
 * This library is free software; you can redistribute it and/or
 * modify it under the terms of the GNU Lesser General Public
 * License as published by the Free Software Foundation; either
 * version 2.1 of the License, or (at your option) any later version.
 *
 * This library is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 * Lesser General Public License for more details.
 *
 * You should have received a copy of the GNU Lesser General Public
 * License along with this library; if not, write to the Free Software
 * Foundation, Inc., 51 Franklin Street, Fifth Floor, Boston, MA  02110-1301  USA
 */

/* Loads a JPEG2000 file through the incremental GdkPixbufLoader API, feeding the bytes in small
 * chunks. This is the path eom/eog use; it requires the module's begin_load/load_increment/stop_load
 * vtable. The full-load path (gdk_pixbuf_new_from_file, exercised by the other tests) does not. */

#include <gdk-pixbuf/gdk-pixbuf.h>

gint main(gint argc, gchar **argv)
{
    GError *error = NULL;
    gchar **env = g_get_environ();
    const gchar *path = g_environ_getenv(env, "TEST_FILE");

    gchar *contents = NULL;
    gsize length = 0;
    g_assert(g_file_get_contents(path, &contents, &length, &error));
    g_assert(error == NULL);

    GdkPixbufLoader *loader = gdk_pixbuf_loader_new_with_type("jp2", &error);
    g_assert(error == NULL);
    g_assert(loader != NULL);

    for(gsize offset = 0; offset < length; offset += 4096)
    {
        gsize n = MIN((gsize) 4096, length - offset);
        g_assert(gdk_pixbuf_loader_write(loader, (const guchar *) contents + offset, n, &error));
        g_assert(error == NULL);
    }

    g_assert(gdk_pixbuf_loader_close(loader, &error));
    g_assert(error == NULL);

    GdkPixbuf *pixbuf = gdk_pixbuf_loader_get_pixbuf(loader);
    g_assert(pixbuf != NULL);
    g_assert(gdk_pixbuf_get_width(pixbuf) == 10);
    g_assert(gdk_pixbuf_get_height(pixbuf) == 10);

    g_object_unref(loader);
    g_free(contents);
    g_strfreev(env);

    return 0;
}
