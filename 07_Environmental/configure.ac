AC_INIT([rhasher], [1.0])
AM_INIT_AUTOMAKE([foreign])
AC_CONFIG_SRCDIR([rhasher.c])
AC_CONFIG_HEADERS([config.h])

AC_PROG_CC

AC_CHECK_HEADERS([rhash.h], [],
    [AC_MSG_ERROR([rhash.h not found])])

AC_CHECK_LIB([rhash], [rhash_msg], [],
    [AC_MSG_ERROR([librhash not found])])

AC_ARG_WITH([readline],
    [AS_HELP_STRING([--without-readline],
        [Build without Readline support])],
    [],
    [with_readline=auto])

have_readline=no

AS_IF([test "x$with_readline" != "xno"], [
    AC_CHECK_HEADERS([readline/readline.h readline/history.h])

    AS_IF([test "x$ac_cv_header_readline_readline_h" = "xyes" &&
           test "x$ac_cv_header_readline_history_h" = "xyes"], [
        AC_CHECK_LIB([readline], [readline], [
            have_readline=yes
            LIBS="-lreadline $LIBS"
        ])
    ])
])

AS_IF([test "x$have_readline" = "xyes"], [
    AC_DEFINE([HAVE_READLINE], [1],
        [Define if Readline is available])
])

AS_IF([test "x$with_readline" = "xyes" &&
       test "x$have_readline" != "xyes"], [
    AC_MSG_ERROR([Readline requested but not found])
])

AC_MSG_NOTICE([Readline support: $have_readline])

AC_CONFIG_FILES([Makefile])
AC_OUTPUT
