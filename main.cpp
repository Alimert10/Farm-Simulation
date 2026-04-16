#include "ferma.h"
#include <iostream>

int main(int argc, char* argv[])
{
    if (argc != 3)
    {
        std::cerr << "Utilizare: " << argv[0]
                  << " <input.txt> <output.out>\n";
        return 1;
    }

    return runFerma(argv[1], argv[2]);
}
