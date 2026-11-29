#include <iostream>
#include <bdd.h>

int main()
{
  bdd_init (100, 10);

  bdd_setvarnum(3);

  bdd x0 = bdd_ithvar(0);
  bdd x1 = bdd_ithvar(1);
  bdd f = x0 & x1;

  std::cout << "node count = " << bdd_nodecount(f) << '\n';

  bdd_done();
}
