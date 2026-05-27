#include <stddef.h>
#include <stdio.h>

/*converting fahrenheit to celsius
cel = (fahr - 32)* 5/9
 */

int main()
{

  float lower, upper, step;
  float cel, fahr;

  lower = 0.0;
  upper = 300.0;
  step = 20.0;

  printf("farhenhiet\t celsius\n");
  while (fahr <= upper)
    {
      cel =  5.0 *(fahr - 32.0) / 9.0;
      printf("%3.0f\t\t %6.1f\n", fahr, cel);
      fahr = fahr + step;
    }

  return 0;
}
