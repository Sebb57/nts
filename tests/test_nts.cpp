#include <gtest/gtest.h>
#include "NanoTekSpice.hpp"

TEST(AdvancedTests, AdvancedFiles)
{
    EXPECT_EQ(nts::ntsBegin("../documentation/nts_advanced/and.nts"), SUCCESS);
    EXPECT_EQ(nts::ntsBegin("../documentation/nts_advanced/and-or-not.nts"), SUCCESS);
    EXPECT_EQ(nts::ntsBegin("../documentation/nts_advanced/altered-counter.nts"), SUCCESS);
}

TEST(ParserTest, InvalidFile)
{
    EXPECT_EQ(nts::ntsBegin("invalid_file.nts"), FAILURE);
}
