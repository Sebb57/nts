#include <gtest/gtest.h>
#include "NanoTekSpice.hpp"

TEST(ParserTests, NonExistentFile)
{
    EXPECT_EQ(nts::ntsBegin("NonExistentFile.nts"), FAILURE);
}

TEST(ParserTests, comments)
{
    EXPECT_EQ(nts::ntsBegin("comments.nts"), SUCCESS);
}

TEST(ParserTests, InvalidLinks)
{
    EXPECT_EQ(nts::ntsBegin("invalid_links.nts"), SUCCESS);
}

TEST(ParserTests, InvalidChipset)
{
    EXPECT_EQ(nts::ntsBegin("invalid_chipsets.nts"), SUCCESS);
}

TEST(ParserTests, NoChipset)
{
    EXPECT_EQ(nts::ntsBegin("no_chipsets.nts"), SUCCESS);
}

class CircuitFilesTest : public ::testing::TestWithParam<const char*> {};

TEST_P(CircuitFilesTest, ValidFiles)
{
    EXPECT_EQ(nts::ntsBegin(GetParam()), SUCCESS);
}

INSTANTIATE_TEST_SUITE_P(
    BasicCircuits,
    CircuitFilesTest,
    ::testing::Values(    
        "../documentation/nts_single/or.nts",
        "../documentation/nts_single/and.nts", 
        "../documentation/nts_single/not.nts", 
        "../documentation/nts_single/xor.nts", 
        "../documentation/nts_single/true.nts",
        "../documentation/nts_single/clock.nts", 
        "../documentation/nts_single/false.nts", 
        "../documentation/nts_single/logger.nts",
        "../documentation/nts_single/4071_or.nts", 
        "../documentation/nts_single/2716_rom.nts",
        "../documentation/nts_single/4001_nor.nts",
        "../documentation/nts_single/4030_xor.nts",
        "../documentation/nts_single/4069_not.nts",
        "../documentation/nts_single/4081_and.nts",
        "../documentation/nts_single/4801_ram.nts",
        "../documentation/nts_single/4011_nand.nts", 
        "../documentation/nts_single/4008_adder.nts",
        "../documentation/nts_single/4094_shift.nts",
        "../documentation/nts_single/4017_johnson.nts", 
        "../documentation/nts_single/4040_counter.nts", 
        "../documentation/nts_single/4514_decoder.nts", 
        "../documentation/nts_single/input_output.nts", 
        "../documentation/nts_single/4013_flipflop.nts",
        "../documentation/nts_single/4512_selector.nts"
    )
);

TEST(CircuitTests, AdvancedFiles)
{
    EXPECT_EQ(nts::ntsBegin("../documentation/nts_advanced/and.nts"), SUCCESS);
    EXPECT_EQ(nts::ntsBegin("../documentation/nts_advanced/and-or-not.nts"), SUCCESS);
    EXPECT_EQ(nts::ntsBegin("../documentation/nts_advanced/altered-counter.nts"), SUCCESS);
}
