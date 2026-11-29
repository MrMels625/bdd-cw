#include <iostream>
#include <fstream>
#include <bdd.h>

std::ofstream allsat("allsat.txt");

void fun(char* varset, int size)
{
  for (size_t i = 0; i < size; ++i)
  {
    allsat << (varset[i] < 0 ? 'X' : (char)('0' + varset[i]));
  }
  allsat << '\n';
}

int main()
{
  bdd_init(10000, 1000);
  bdd_gbc_hook(nullptr);

  bdd_setvarnum(6);

  bdd a1 = bdd_ithvar(0);
  bdd a2 = bdd_ithvar(1);
  bdd a3 = bdd_ithvar(2);
  bdd b1 = bdd_ithvar(3);
  bdd b2 = bdd_ithvar(4);
  bdd b3 = bdd_ithvar(5);

  bdd g = a1 & b1 | a2 & b2 | a3 & b3;

  std::cout << "a1 < a2 < a3 < b1 < b2 < b3: " << bdd_nodecount(g) << " nodes\n";

  {
    std::ofstream file("bdd1.txt");
    file << bdddot << g << '\n';
    file.close();
  }

  bdd_swapvar(1, 3);
  bdd_swapvar(2, 1);
  bdd_swapvar(2, 4);

  std::cout << "a1 < b1 < a2 < b2 < a3 < b3: " << bdd_nodecount(g) << " nodes\n";

  {
    std::ofstream file ("bdd2.txt");
    file << bdddot << g << '\n';
    file.close();
  }

  {
    std::ofstream file("set.txt");
    file << bdd_satcount(g) << " sats:\n";
    file << bddset << g << '\n';
    file.close();
  }

  {
    allsat << bdd_satcount(g) << " sats:\n";
    bdd_allsat(g, fun);
    allsat.close();
  }

  bdd_done();
}
