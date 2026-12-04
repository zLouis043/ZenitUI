#include "TestFramework.hpp"
#include "ZenitUI.hpp"
#include <cstdio>

using namespace ZenitUI;

TEST(MemoryFootprint, report_sizes)
{
    std::printf("sizeof(Value)         = %zu B\n", sizeof(Value));
    std::printf("sizeof(Spacing)       = %zu B\n", sizeof(Spacing));
    std::printf("sizeof(Style)         = %zu B\n", sizeof(Style));
    std::printf("sizeof(ComputedStyle) = %zu B\n", sizeof(ComputedStyle));
    std::printf("sizeof(StyleResolver) = %zu B\n", sizeof(StyleResolver));
    std::printf("sizeof(Layout)        = %zu B\n", sizeof(Layout));
    CHECK(sizeof(Value) > 0);
}