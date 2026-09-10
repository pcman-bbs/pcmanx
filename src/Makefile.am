SUBDIRS = charset core

localedir = $(datadir)/locale
LIBPCMANX_CORE = $(top_builddir)/src/core/libpcmanx_core.la

bin_PROGRAMS = pcmanx

AM_CPPFLAGS = \
	$(LTDLINCL) \
	-I$(top_srcdir)/src/core \
	-I$(top_srcdir)/src/view \
	-I$(top_srcdir)/src/charset \
	$(GUI_CFLAGS) \
	$(SCRIPT_CFLAGS) \
	-DLOCALEDIR=\"$(localedir)\" \
	-DDATADIR=\"$(datadir)\"

# Link order matters. GNU ld resolves symbols in a single left-to-right
# pass over the link line, so a static archive must appear BEFORE the
# libraries that satisfy the symbols it needs. $(LIBPCMANX_CORE) is such
# an archive: putting $(GUI_LIBS) first means the GUI libraries have
# already been scanned by the time the archive is pulled in, and any
# GUI/library symbol first referenced from inside it stays unresolved.
pcmanx_LDADD = $(LIBPCMANX_CORE) $(SCRIPT_LIBS) $(LIBUTIL) $(LIBLTDL) $(GUI_LIBS)
pcmanx_DEPENDENCIES = $(LTDLDEPS)

OPTIONAL_DOCKLET = \
	docklet/api.h \
	docklet/clipboard.c

OPTIONAL_NOTIFIER = \
	notifier/api.h \
	notifier/notifier-impl.c \
	notifier/working_area.h \
	notifier/working_area.c

OPTIONAL_SCRIPT = \
	script/api.h \
	script/script.cpp

OPTIONAL_NANCY = \
	nancy_bot/api.h \
	nancy_bot/nancybot.cpp \
	nancy_bot/msgdata.cpp \
	nancy_bot/msgdata.h \
	nancy_bot/botutil.h

EXTRA_DIST = \
	$(OPTIONAL_DOCKLET) \
	$(OPTIONAL_NOTIFIER) \
	$(OPTIONAL_SCRIPT) \
	$(OPTIONAL_NANCY)

if USE_DOCKLET
DOCKLET_SOURCES = $(OPTIONAL_DOCKLET)
endif

if USE_NOTIFIER
NOTIFIER_SOURCES = $(OPTIONAL_NOTIFIER)
endif

if USE_SCRIPT
SCRIPT_SOURCES = $(OPTIONAL_SCRIPT)
endif

if USE_NANCY
NANCY_SOURCES = $(OPTIONAL_NANCY)
endif

VIEW_IMPLEMENTATION_SOURCES = \
	view/telnetcon.cpp view/telnetcon.h \
	view/telnetview.cpp view/telnetview.h \
	view/editor.cpp view/editor.h \
	view/editorview.cpp view/editorview.h

if USE_IPLOOKUP
QQWRYSEEKER_SOURCES = \
	qqwryseeker/qqwryseeker.c qqwryseeker/qqwryseeker.h
endif

pcmanx_SOURCES = \
	$(DOCKLET_SOURCES) \
	$(NOTIFIER_SOURCES) \
	$(SCRIPT_SOURCES) \
	$(NANCY_SOURCES) \
	$(VIEW_IMPLEMENTATION_SOURCES) \
	$(QQWRYSEEKER_SOURCES) \
	appconfig.cpp appconfig.h \
	notebook.cpp notebook.h \
	sitelistdlg.cpp sitelistdlg.h \
	generalprefpage.cpp generalprefpage.h \
	pcmanx_gtk2.cpp \
	sitepage.cpp sitepage.h \
	configfile.cpp configfile.h \
	inputdialog.cpp inputdialog.h \
	prefdlg.cpp prefdlg.h \
	keysettingpage.cpp keysettingpage.h \
	dialog.cpp dialog.h \
	listbox.cpp listbox.h \
	editfavdlg.cpp editfavdlg.h \
	mainframe.cpp mainframe.h \
	sitedlg.cpp sitedlg.h \
	emoticondlg.cpp emoticondlg.h \
	autologinpage.cpp autologinpage.h \
	downarticledlg.cpp downarticledlg.h
