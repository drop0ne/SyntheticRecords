#include "synthetic.hpp"
#include "../driver.h"
static int row(uint32_t seed, uint32_t index)
{
    try { return puts(synthetic::record(seed, index).c_str()) == EOF; }
    catch (const std::bad_alloc &) { return 1; }
}
