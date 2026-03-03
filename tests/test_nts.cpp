#include <gtest/gtest.h>
#include "NanoTekSpice.hpp"

TEST(NanoTekSpiceTest, BasicExecution)
{
    EXPECT_EQ(nts::ntsBegin("../documentation/nts_single/4094_shift.nts"), SUCCESS);
}
TEST(ParserTest, InvalidFile)
{
    EXPECT_EQ(nts::ntsBegin("invalid_file.nts"), FAILURE);
}
