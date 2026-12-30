#include "synthetic.h"
#include "../driver.h"
static int row(uint32_t seed, uint32_t index)
{
    char s[SYNTHETIC_CAP];
    return !synthetic_record(seed, index, s, sizeof s) || puts(s) == EOF;
}
