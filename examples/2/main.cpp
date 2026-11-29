#include <iostream>
#include <fstream>
#include <bdd.h>

int main()
{
  bdd_init(1000, 100);

  bdd_setvarnum(6);

  bdd a1 = bdd_ithvar(0);
  bdd a2 = bdd_ithvar(1);
  bdd a3 = bdd_ithvar(2);
  bdd b1 = bdd_ithvar(3);
  bdd b2 = bdd_ithvar(4);
  bdd b3 = bdd_ithvar(5);

  bdd g = a1 & b1 | a2 & b2 | a3 & b3;

  std::cout << "a1 < a2 < a3 < b1 < b2 < b3: " << bdd_nodecount(g) << " nodes\n";

  std::ofstream file("bdd1.txt");
  file << bdddot << g << '\n';
  file.close();
}
