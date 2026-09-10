/*
 * src/clipboard.c - X clipboard hack to detect if X application is running
 *
 * Copyright (c) 2005
 *	Jim Huang <jserv.tw@gmail.com>
 *
 * Copyright (c) 1999
 *	Elliot Lee <sopwith@redhat.com>, Red Hat, Inc.
 *
 * Licensed under the GNU GPL v2.  See COPYING.
 */

#include <gdk/gdkx.h>
#include <gtk/gtk.h>

#define CLIPBOARD_NAME \
	"PCMANX_SELECTION"

/*
 * clipboard_get_func - dummy get_func for gtk_clipboard_set_with_data ()
 */
static void
clipboard_get_func(
		GtkClipboard *clipboard G_GNUC_UNUSED,
		GtkSelectionData *selection_data G_GNUC_UNUSED,
		guint info G_GNUC_UNUSED,
		gpointer user_data_or_owner G_GNUC_UNUSED)
{
}

/*
 * clipboard_clear_func - dummy clear_func for gtk_clipboard_set_with_data ()
 */
static void clipboard_clear_func(
		GtkClipboard *clipboard G_GNUC_UNUSED,
		gpointer user_data_or_owner G_GNUC_UNUSED)
{
}

/*
 * detect_get_clipboard - try and get the CLIPBOARD_NAME clipboard
 *
 * Returns TRUE if successfully retrieved and FALSE otherwise.
 */
gboolean detect_get_clipboard()
{
	static const GtkTargetEntry targets[] = { {CLIPBOARD_NAME, 0, 0} };
	gboolean retval = FALSE;
	GtkClipboard *clipboard;
	Atom atom;
	Display *xdisplay;

	/*
	 * Obtain the X11 display explicitly instead of relying on the
	 * GDK_DISPLAY() macro, and bail out if it is not open yet.
	 *
	 * detect_get_clipboard() runs very early, before the main window is
	 * created, and the default display is opened lazily: querying it at
	 * this point can still yield NULL. GDK_DISPLAY() was an unchecked
	 * macro that expanded to gdk_display_get_default() and then to the
	 * display's XDisplay, so it happily produced NULL and handed it
	 * straight to XGrabServer(), which dereferences it and crashes.
	 *
	 * gdk_x11_get_default_xdisplay() resolves the display even in this
	 * early phase, which is also exactly the handle the raw X calls
	 * below need.
	 */
	xdisplay = gdk_x11_get_default_xdisplay();
	if (!xdisplay)
		return FALSE;

	atom = gdk_x11_get_xatom_by_name(CLIPBOARD_NAME);

	XGrabServer(xdisplay);

	if (XGetSelectionOwner(xdisplay, atom) != None)
		goto out;

	clipboard = gtk_clipboard_get(gdk_atom_intern(CLIPBOARD_NAME, FALSE));

	if (gtk_clipboard_set_with_data(
			clipboard, targets,
			G_N_ELEMENTS (targets),
			clipboard_get_func,
			clipboard_clear_func, NULL))
		retval = TRUE;

out:
	XUngrabServer (xdisplay);
	gdk_flush ();

	return retval;
}
