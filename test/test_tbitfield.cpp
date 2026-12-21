#include "tbitfield.h"

#include <gtest.h>

#include <sstream>
#include <string>

TEST(TBitField, can_create_bitfield_with_positive_length)
{
  ASSERT_NO_THROW(TBitField bf(3));
}

TEST(TBitField, can_get_length)
{
  TBitField bf(3);

  EXPECT_EQ(3, bf.GetLength());
}

TEST(TBitField, new_bitfield_is_set_to_zero)
{
  TBitField bf(100);

  int sum = 0;
  for (int i = 0; i < bf.GetLength(); i++)
  {
    sum += bf.GetBit(i);
  }

  EXPECT_EQ(0, sum);
}

TEST(TBitField, can_set_bit)
{
  TBitField bf(10);

  EXPECT_EQ(0, bf.GetBit(3));

  bf.SetBit(3);
  EXPECT_NE(0, bf.GetBit(3));
}

TEST(TBitField, can_clear_bit)
{
  TBitField bf(10);

  int bitIdx = 3;

  bf.SetBit(bitIdx);
  EXPECT_NE(0, bf.GetBit(bitIdx));

  bf.ClrBit(bitIdx);
  EXPECT_EQ(0, bf.GetBit(bitIdx));
}

TEST(TBitField, throws_when_create_bitfield_with_negative_length)
{
  ASSERT_ANY_THROW(TBitField bf(-3));
}

TEST(TBitField, throws_when_set_bit_with_negative_index)
{
  TBitField bf(10);

  ASSERT_ANY_THROW(bf.SetBit(-3));
}

TEST(TBitField, throws_when_set_bit_with_too_large_index)
{
  TBitField bf(10);

  ASSERT_ANY_THROW(bf.SetBit(11));
}

TEST(TBitField, throws_when_get_bit_with_negative_index)
{
  TBitField bf(10);

  ASSERT_ANY_THROW(bf.GetBit(-3));
}

TEST(TBitField, throws_when_get_bit_with_too_large_index)
{
  TBitField bf(10);

  ASSERT_ANY_THROW(bf.GetBit(11));
}

TEST(TBitField, throws_when_clear_bit_with_negative_index)
{
  TBitField bf(10);

  ASSERT_ANY_THROW(bf.ClrBit(-3));
}

TEST(TBitField, throws_when_clear_bit_with_too_large_index)
{
  TBitField bf(10);

  ASSERT_ANY_THROW(bf.ClrBit(11));
}

TEST(TBitField, can_assign_bitfields_of_equal_size)
{
  const int size = 2;
  TBitField bf1(size), bf2(size);
  for (int i = 0; i < size; i++)
  {
    bf1.SetBit(i);
  }
  bf2 = bf1;

  EXPECT_NE(0, bf2.GetBit(0));
  EXPECT_NE(0, bf2.GetBit(1));
}

TEST(TBitField, assign_operator_changes_bitfield_size)
{
  const int size1 = 2, size2 = 5;
  TBitField bf1(size1), bf2(size2);
  for (int i = 0; i < size1; i++)
  {
    bf1.SetBit(i);
  }
  bf2 = bf1;

  EXPECT_EQ(2, bf2.GetLength());
}

TEST(TBitField, can_assign_bitfields_of_non_equal_size)
{
  const int size1 = 2, size2 = 5;
  TBitField bf1(size1), bf2(size2);
  for (int i = 0; i < size1; i++)
  {
    bf1.SetBit(i);
  }
  bf2 = bf1;

  EXPECT_NE(0, bf2.GetBit(0));
  EXPECT_NE(0, bf2.GetBit(1));
}

TEST(TBitField, compare_equal_bitfields_of_equal_size)
{
  const int size = 2;
  TBitField bf1(size), bf2(size);
  for (int i = 0; i < size; i++)
  {
    bf1.SetBit(i);
  }
  bf2 = bf1;

  EXPECT_EQ(bf1, bf2);
}

TEST(TBitField, or_operator_applied_to_bitfields_of_equal_size)
{
  const int size = 4;
  TBitField bf1(size), bf2(size), expBf(size);
  // bf1 = 0011
  bf1.SetBit(2);
  bf1.SetBit(3);
  // bf2 = 0101
  bf2.SetBit(1);
  bf2.SetBit(3);

  // expBf = 0111
  expBf.SetBit(1);
  expBf.SetBit(2);
  expBf.SetBit(3);

  EXPECT_EQ(expBf, bf1 | bf2);
}

TEST(TBitField, or_operator_applied_to_bitfields_of_non_equal_size)
{
  const int size1 = 4, size2 = 5;
  TBitField bf1(size1), bf2(size2), expBf(size2);
  // bf1 = 0011
  bf1.SetBit(2);
  bf1.SetBit(3);
  // bf2 = 01010
  bf2.SetBit(1);
  bf2.SetBit(3);

  // expBf = 01110
  expBf.SetBit(1);
  expBf.SetBit(2);
  expBf.SetBit(3);

  EXPECT_EQ(expBf, bf1 | bf2);
}

TEST(TBitField, and_operator_applied_to_bitfields_of_equal_size)
{
  const int size = 4;
  TBitField bf1(size), bf2(size), expBf(size);
  // bf1 = 0011
  bf1.SetBit(2);
  bf1.SetBit(3);
  // bf2 = 0101
  bf2.SetBit(1);
  bf2.SetBit(3);

  // expBf = 0001
  expBf.SetBit(3);

  EXPECT_EQ(expBf, bf1 & bf2);
}

TEST(TBitField, and_operator_applied_to_bitfields_of_non_equal_size)
{
  const int size1 = 4, size2 = 5;
  TBitField bf1(size1), bf2(size2), expBf(size2);
  // bf1 = 0011
  bf1.SetBit(2);
  bf1.SetBit(3);
  // bf2 = 01010
  bf2.SetBit(1);
  bf2.SetBit(3);

  // expBf = 00010
  expBf.SetBit(3);

  EXPECT_EQ(expBf, bf1 & bf2);
}

TEST(TBitField, can_invert_bitfield)
{
  const int size = 2;
  TBitField bf(size), negBf(size), expNegBf(size);
  // bf = 01
  bf.SetBit(1);
  negBf = ~bf;

  // expNegBf = 10
  expNegBf.SetBit(0);

  EXPECT_EQ(expNegBf, negBf);
}

TEST(TBitField, can_invert_large_bitfield)
{
  const int size = 38;
  TBitField bf(size), negBf(size), expNegBf(size);
  bf.SetBit(35);
  negBf = ~bf;

  for(int i = 0; i < size; i++)
    expNegBf.SetBit(i);
  expNegBf.ClrBit(35);

  EXPECT_EQ(expNegBf, negBf);
}

TEST(TBitField, invert_plus_and_operator_on_different_size_bitfield)
{
  const int firstSze = 4, secondSize = 8;
  TBitField firstBf(firstSze), negFirstBf(firstSze), secondBf(secondSize), testBf(secondSize);
  // firstBf = 0001
  firstBf.SetBit(0);
  negFirstBf = ~firstBf;
  // negFirstBf = 1110

  // secondBf = 00011000
  secondBf.SetBit(3);
  secondBf.SetBit(4);

  // testBf = 00001000
  testBf.SetBit(3);

  EXPECT_EQ(secondBf & negFirstBf, testBf);
}

TEST(TBitField, can_invert_many_random_bits_bitfield)
{
  const int size = 38;
  TBitField bf(size), negBf(size), expNegBf(size);

  std::vector<int> bits;
  bits.push_back(0);
  bits.push_back(1);
  bits.push_back(14);
  bits.push_back(16);
  bits.push_back(33);
  bits.push_back(37);

  for (unsigned int i = 0; i < bits.size(); i++)
    bf.SetBit(bits[i]);

  negBf = ~bf;

  for(int i = 0; i < size; i++)
    expNegBf.SetBit(i);
  for (unsigned int i = 0; i < bits.size(); i++)
    expNegBf.ClrBit(bits[i]);

  EXPECT_EQ(expNegBf, negBf);
}

TEST(TBitField, bitfields_with_different_bits_are_not_equal)
{
  const int size = 4;
  TBitField bf1(size), bf2(size);

  bf1.SetBit(1);
  bf1.SetBit(3);

  bf2.SetBit(1);
  bf2.SetBit(2);

  EXPECT_NE(bf1, bf2);
}

TEST(TBitField, can_work_with_zero_length)
{
  TBitField bf(0), copy(bf);

  EXPECT_EQ(0, bf.GetLength());
  EXPECT_EQ(bf, copy);
  EXPECT_EQ(bf, ~bf);
  EXPECT_ANY_THROW(bf.GetBit(0));
  EXPECT_ANY_THROW(bf.SetBit(0));
  EXPECT_ANY_THROW(bf.ClrBit(0));
}

TEST(TBitField, works_with_bits_around_machine_word_boundary)
{
  const int size = 70;
  const int indexes[] = { 31, 32, 33, 63, 64, 69 };
  TBitField bf(size);

  for (unsigned int i = 0; i < sizeof(indexes) / sizeof(indexes[0]); ++i)
    bf.SetBit(indexes[i]);

  for (int i = 0; i < size; ++i)
  {
    bool expected = false;
    for (unsigned int j = 0; j < sizeof(indexes) / sizeof(indexes[0]); ++j)
      if (i == indexes[j])
        expected = true;
    EXPECT_EQ(expected ? 1 : 0, bf.GetBit(i));
  }

  bf.ClrBit(32);
  EXPECT_EQ(0, bf.GetBit(32));
  EXPECT_EQ(1, bf.GetBit(31));
  EXPECT_EQ(1, bf.GetBit(33));
}

TEST(TBitField, double_clear_leaves_bit_zero)
{
  TBitField bf(40);
  bf.SetBit(20);

  bf.ClrBit(20);
  bf.ClrBit(20);

  EXPECT_EQ(0, bf.GetBit(20));
  EXPECT_EQ(0, bf.GetBit(19));
  EXPECT_EQ(0, bf.GetBit(21));
}

TEST(TBitField, copy_constructor_creates_independent_memory)
{
  TBitField original(40), copy(original);
  original.SetBit(35);
  copy.SetBit(2);

  EXPECT_EQ(0, original.GetBit(2));
  EXPECT_EQ(1, original.GetBit(35));
  EXPECT_EQ(1, copy.GetBit(2));
  EXPECT_EQ(0, copy.GetBit(35));
}

TEST(TBitField, self_assignment_preserves_bitfield)
{
  TBitField bf(37);
  bf.SetBit(0);
  bf.SetBit(36);

  TBitField &alias = bf;
  bf = alias;

  EXPECT_EQ(37, bf.GetLength());
  EXPECT_EQ(1, bf.GetBit(0));
  EXPECT_EQ(1, bf.GetBit(36));
}

TEST(TBitField, bitwise_operators_support_both_operand_orders_for_different_lengths)
{
  TBitField small(3), large(40);
  small.SetBit(0);
  small.SetBit(2);
  large.SetBit(1);
  large.SetBit(2);
  large.SetBit(39);

  TBitField united(40);
  united.SetBit(0);
  united.SetBit(1);
  united.SetBit(2);
  united.SetBit(39);

  TBitField intersected(40);
  intersected.SetBit(2);

  EXPECT_EQ(united, small | large);
  EXPECT_EQ(united, large | small);
  EXPECT_EQ(intersected, small & large);
  EXPECT_EQ(intersected, large & small);
  EXPECT_EQ(40, (small & large).GetLength());
}

TEST(TBitField, chained_bitwise_operators_do_not_modify_operands)
{
  TBitField a(8), b(8), c(8), expected(8);
  a.SetBit(0);
  b.SetBit(3);
  c.SetBit(7);
  expected.SetBit(0);
  expected.SetBit(3);
  expected.SetBit(7);

  EXPECT_EQ(expected, a | b | c);
  EXPECT_EQ(1, a.GetBit(0));
  EXPECT_EQ(0, a.GetBit(3));
  EXPECT_EQ(0, a.GetBit(7));
}

TEST(TBitField, streams_use_low_to_high_bit_string)
{
  TBitField source(6), restored(6);
  source.SetBit(1);
  source.SetBit(4);

  std::ostringstream output;
  output << source;
  EXPECT_EQ(std::string("010010"), output.str());

  std::istringstream input(" 010010");
  input >> restored;
  EXPECT_FALSE(input.fail());
  EXPECT_EQ(source, restored);
}

TEST(TBitField, invalid_stream_input_sets_failbit_and_keeps_value)
{
  TBitField bf(4);
  bf.SetBit(3);
  std::istringstream input("01x1");

  input >> bf;

  EXPECT_TRUE(input.fail());
  EXPECT_EQ(1, bf.GetBit(3));
}
