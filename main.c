#include <stdio.h>
#include "tableau.h"
#include "deplacement.h"
#include "autres.h"

int main (void)
{

  setlocale(LC_ALL, "");
  printf("\033[2J\033[H");
  premier_menu();
  return (0);
}
