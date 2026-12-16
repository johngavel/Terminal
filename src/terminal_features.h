#ifndef GAVEL_TERMINAL_FEATURES_H
#define GAVEL_TERMINAL_FEATURES_H

/* Defined Feature Macros to turn on/off specific features - This can save memory or computing power.
 * Pass -DTERMINAL_NO_<FEATURE> via compiler flags (or comment out below) to disable a feature. */

#ifndef TERMINAL_NO_DEBUG
#define TERMINAL_ENABLE_DEBUG // Give the Terminal a Debug Object to register outputs with
#endif
#ifndef TERMINAL_NO_COLORS
#define TERMINAL_COLORS // Gives the Terminal the escape code to print in color
#endif
#ifndef TERMINAL_NO_TAB
#define TERMINAL_TAB // Tab Auto-Complete Feature
#endif
#ifndef TERMINAL_NO_LOGGING
#define TERMINAL_LOGGING // Logging features of TRACE, INFO, WARNING, ERROR, HELP, PASSED, FAILED, PROMPT
#endif
#ifndef TERMINAL_NO_BANNER
#define TERMINAL_BANNER // User generated banner that is used at start-up
#endif
#ifndef TERMINAL_NO_HEX_STRING
#define TERMINAL_HEX_STRING // Diagnostics prints that do HEX printing for the user
#endif

#ifndef TERMINAL_NO_HELP
#define TERMINAL_STANDARD_COMMANDS_TERMINAL_HELP
#endif
#ifndef TERMINAL_NO_HISTORY
#define TERMINAL_STANDARD_COMMANDS_TERMINAL_HISTORY
#endif
#ifndef TERMINAL_NO_EDITING
#define TERMINAL_STANDARD_COMMANDS_TERMINAL_EDITING
#endif
#ifndef TERMINAL_NO_CLEAR
#define TERMINAL_STANDARD_COMMANDS_TERMINAL_CLEAR
#endif
#ifndef TERMINAL_NO_RESET
#define TERMINAL_STANDARD_COMMANDS_TERMINAL_RESET
#endif
#ifndef TERMINAL_NO_STTY
#define TERMINAL_STANDARD_COMMANDS_TERMINAL_STTY
#endif
#ifndef TERMINAL_NO_DIAGNOSTICS
#define TERMINAL_STANDARD_COMMANDS_TERMINAL_DIAGNOSTICS
#endif

/*******************************************************/

#ifndef GAVEL_TERMINAL_MAX_CMD
#ifdef MAX_TERM_CMD
#define GAVEL_TERMINAL_MAX_CMD MAX_TERM_CMD
#else
#define GAVEL_TERMINAL_MAX_CMD 50
#endif
#endif
#ifndef MAX_TERM_CMD
#define MAX_TERM_CMD GAVEL_TERMINAL_MAX_CMD
#endif

#ifndef GAVEL_TERMINAL_MAX_INPUT_LINE
#ifdef MAX_INPUT_LINE
#define GAVEL_TERMINAL_MAX_INPUT_LINE MAX_INPUT_LINE
#else
#define GAVEL_TERMINAL_MAX_INPUT_LINE 80
#endif
#endif
#ifndef MAX_INPUT_LINE
#define MAX_INPUT_LINE GAVEL_TERMINAL_MAX_INPUT_LINE
#endif

#ifndef GAVEL_TERMINAL_MAX_CONTEXT
#ifdef MAX_CONTEXT
#define GAVEL_TERMINAL_MAX_CONTEXT MAX_CONTEXT
#else
#define GAVEL_TERMINAL_MAX_CONTEXT 4
#endif
#endif
#ifndef MAX_CONTEXT
#define MAX_CONTEXT GAVEL_TERMINAL_MAX_CONTEXT
#endif

#ifndef GAVEL_TERMINAL_LOOP_BUDGET
#define GAVEL_TERMINAL_LOOP_BUDGET GAVEL_TERMINAL_MAX_INPUT_LINE
#endif

#ifdef TERMINAL_STANDARD_COMMANDS_TERMINAL_HISTORY
#ifndef GAVEL_TERMINAL_HISTORY_BUFFER
#ifdef HISTORY_BUFFER
#define GAVEL_TERMINAL_HISTORY_BUFFER HISTORY_BUFFER
#else
#define GAVEL_TERMINAL_HISTORY_BUFFER 10
#endif
#endif
#ifndef HISTORY_BUFFER
#define HISTORY_BUFFER GAVEL_TERMINAL_HISTORY_BUFFER
#endif
#endif

#endif // GAVEL_TERMINAL_FEATURES_H