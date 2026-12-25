/*
 * web_shim.c - the only C written for the browser build of Aftermath.
 *
 * The interpreter itself is compiled from the original source, unchanged
 * apart from one rename done by build.sh: am.c's interpreter() loop, which
 * blocks waiting on the keyboard, becomes interpreter_orig() and the version
 * below takes its place. That lets main() run the normal start-up (aminit and
 * the class library) and then return, leaving the interpreter alive so the
 * page can hand it one line at a time through am_eval().
 */

#include <stdio.h>
#include <string.h>
#include <emscripten.h>
#include "amtypes.h"
#include "global.h"

extern CharP (*newline)();
extern CharP knewline();
extern char  line[KSTR];
extern int   LINES, COLS;
extern int   lexExecString();
extern void  pstack();
extern int   notstopped;

/* Run every line of any file that has been pushed with "load". */
static void drain(void)
{
  while (newline != knewline) {
    strcpy(line, newline());
    lexExecString(line);
    lexExecString("");
  }
}

/* Replacement for the keyboard loop: finish start-up files, then return. */
int interpreter(int stat, int dummy)
{
  drain();
  fflush(stdout);
  return 0;
}

/* Interpret one line, exactly as if it had been typed at the >> prompt.
   Returns 1 if it ran cleanly, 0 if Aftermath stopped with an error. */
EMSCRIPTEN_KEEPALIVE
int am_eval(const char *text)
{
  if (strlen(text) >= 255) {
    printf("Error:  Input dimension has been exceeded\n");
    fflush(stdout);
    return 0;
  }
  notstopped = 1;
  strcpy(line, text);
  lexExecString(line);
  lexExecString("");
  drain();
  fflush(stdout);
  return (int)notstopped;
}

/* Print the stack the way the prompt does (top of stack is line 0). */
EMSCRIPTEN_KEEPALIVE
void am_stack(void)
{
  int saveLines = LINES;
  LINES = 400;
  pstack();
  LINES = saveLines;
  fflush(stdout);
}

/* Aftermath shells out for a few things (psam, ps2pdf, rm, clear ...).
   A browser has no shell, so the command string is handed to the page. */
EM_JS(int, am_js_system, (const char *cmd), {
  return Module.amSystem ? (Module.amSystem(UTF8ToString(cmd)) | 0) : -1;
});

int system(const char *cmd)
{
  if (!cmd) return 0;
  fflush(NULL);
  return am_js_system(cmd);
}
