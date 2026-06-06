
#include "cmdrules.h"

/*HELP rules
  /rules
  Shows rules.
 */

#if INTERFACE
#define UCMD_RULES {N"rules", &cmd_rules} // AHA! HERE!
#endif

void
cmd_rules(char * UNUSED(cmd), char * arg)
{
  FILE *fptr;
  fptr = fopen("rules.txt", "r");

  if (!fptr) {
    printf_chat("Could not open rules.txt");
    return;
  }

  printf_chat(" * Server Rules * ");
  
  char line[1024];
  while (fgets(line, sizeof(line), fptr)) {
    size_t len = strlen(line);
    if (len > 0 && line[len - 1] == '\n') {
      line[len - 1] = '\0';
    }

    if (line[0] != '\0') {
      printf_chat("%s", line);
    }
  }

  fclose(fptr);
}
