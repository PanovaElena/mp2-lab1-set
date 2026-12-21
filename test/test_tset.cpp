#include "tset.h"

#include <gtest.h>

#include <sstream>
#include <string>

TEST(TSet, can_get_max_power_set)
{
  const int size = 5;
  TSet set(size);

  EXPECT_EQ(size, set.GetMaxPower());
}

TEST(TSet, can_insert_non_existing_element)
{
  const int size = 5, k = 3;
  TSet set(size);
  set.InsElem(k);

  EXPECT_NE(set.IsMember(k), 0);
}

TEST(TSet, can_insert_existing_element)
{
  const int size = 5;
  const int k = 3;
  TSet set(size);
  set.InsElem(k);
  set.InsElem(k);

  EXPECT_NE(set.IsMember(k), 0);
}

TEST(TSet, can_delete_non_existing_element)
{
  const int size = 5, k = 3;
  TSet set(size);
  set.DelElem(k);

  EXPECT_EQ(set.IsMember(k), 0);
}

TEST(TSet, can_delete_existing_element)
{
  const int size = 5, k = 3;
  TSet set(size);

  set.InsElem(k);
  EXPECT_GT(set.IsMember(k), 0);

  set.DelElem(k);
  EXPECT_EQ(set.IsMember(k), 0);
}

TEST(TSet, compare_two_sets_of_non_equal_sizes)
{
  const int size1 = 4, size2 = 6;
  TSet set1(size1), set2(size2);

  EXPECT_EQ(1, set1 != set2);
}

TEST(TSet, compare_two_equal_sets)
{
  const int size = 4;
  TSet set1(size), set2(size);
  // set1 = set2 = {1, 3}
  set1.InsElem(1);
  set1.InsElem(3);
  set2.InsElem(1);
  set2.InsElem(3);

  EXPECT_EQ(set1, set2);
}

TEST(TSet, compare_two_non_equal_sets)
{
  const int size = 4;
  TSet set1(size), set2(size);
  // set1 = {1, 3}
  set1.InsElem(1);
  set1.InsElem(3);
  // set2 = {1, 2}
  set2.InsElem(1);
  set2.InsElem(2);

  EXPECT_EQ(1, set1 != set2);
}

TEST(TSet, can_assign_set_of_equal_size)
{
  const int size = 4;
  TSet set1(size), set2(size);
  // set1 = {1, 3}
  set1.InsElem(1);
  set1.InsElem(3);
  set2 = set1;

  EXPECT_EQ(set1, set2);
}

TEST(TSet, can_assign_set_of_greater_size)
{
  const int size1 = 4, size2 = 6;
  TSet set1(size1), set2(size2);
  // set1 = {1, 3}
  set1.InsElem(1);
  set1.InsElem(3);
  set2 = set1;

  EXPECT_EQ(set1, set2);
}

TEST(TSet, can_assign_set_of_less_size)
{
  const int size1 = 6, size2 = 4;
  TSet set1(size1), set2(size2);
  // set1 = {1, 3, 5}
  set1.InsElem(1);
  set1.InsElem(3);
  set1.InsElem(5);
  set2 = set1;

  EXPECT_EQ(set1, set2);
}

TEST(TSet, can_insert_non_existing_element_using_plus_operator)
{
  const int size = 4;
  const int k = 3;
  TSet set(size), updatedSet(size);
  set.InsElem(0);
  set.InsElem(2);
  updatedSet = set + k;

  EXPECT_NE(0, updatedSet.IsMember(k));
}

TEST(TSet, throws_when_insert_non_existing_element_out_of_range_using_plus_operator)
{
  const int size = 4;
  const int k = 6;
  TSet set(size), updatedSet(size);
  set.InsElem(0);
  set.InsElem(2);

  ASSERT_ANY_THROW(updatedSet = set + k);
}

TEST(TSet, can_insert_existing_element_using_plus_operator)
{
  const int size = 4;
  const int k = 3;
  TSet set(size), updatedSet(size);
  set.InsElem(0);
  set.InsElem(k);
  updatedSet = set + k;

  EXPECT_NE(0, set.IsMember(k));
}

TEST(TSet, check_size_of_the_combination_of_two_sets_of_equal_size)
{
  const int size = 5;
  TSet set1(size), set2(size), set3(size);
  // set1 = {1, 2, 4}
  set1.InsElem(1);
  set1.InsElem(2);
  set1.InsElem(4);
  // set2 = {0, 1, 2}
  set2.InsElem(0);
  set2.InsElem(1);
  set2.InsElem(2);
  set3 = set1 + set2;

  EXPECT_EQ(size, set3.GetMaxPower());
}

TEST(TSet, can_combine_two_sets_of_equal_size)
{
  const int size = 5;
  TSet set1(size), set2(size), set3(size), expSet(size);
  // set1 = {1, 2, 4}
  set1.InsElem(1);
  set1.InsElem(2);
  set1.InsElem(4);
  // set2 = {0, 1, 2}
  set2.InsElem(0);
  set2.InsElem(1);
  set2.InsElem(2);
  set3 = set1 + set2;
  // expSet = {0, 1, 2, 4}
  expSet.InsElem(0);
  expSet.InsElem(1);
  expSet.InsElem(2);
  expSet.InsElem(4);

  EXPECT_EQ(expSet, set3);
}

TEST(TSet, check_size_changes_of_the_combination_of_two_sets_of_non_equal_size)
{
  const int size1 = 5, size2 = 7;
  TSet set1(size1), set2(size2), set3(size1);
  // set1 = {1, 2, 4}
  set1.InsElem(1);
  set1.InsElem(2);
  set1.InsElem(4);
  // set2 = {0, 1, 2}
  set2.InsElem(0);
  set2.InsElem(1);
  set2.InsElem(2);
  set3 = set1 + set2;

  EXPECT_EQ(size2, set3.GetMaxPower());
}

TEST(TSet, can_combine_two_sets_of_non_equal_size)
{
  const int size1 = 5, size2 = 7;
  TSet set1(size1), set2(size2), set3(size1), expSet(size2);
  // set1 = {1, 2, 4}
  set1.InsElem(1);
  set1.InsElem(2);
  set1.InsElem(4);
  // set2 = {0, 1, 2, 6}
  set2.InsElem(0);
  set2.InsElem(1);
  set2.InsElem(2);
  set2.InsElem(6);
  set3 = set1 + set2;
  // expSet = {0, 1, 2, 4, 6}
  expSet.InsElem(0);
  expSet.InsElem(1);
  expSet.InsElem(2);
  expSet.InsElem(4);
  expSet.InsElem(6);

  EXPECT_EQ(expSet, set3);
}

TEST(TSet, can_intersect_two_sets_of_equal_size)
{
  const int size = 5;
  TSet set1(size), set2(size), set3(size), expSet(size);
  // set1 = {1, 2, 4}
  set1.InsElem(1);
  set1.InsElem(2);
  set1.InsElem(4);
  // set2 = {0, 1, 2}
  set2.InsElem(0);
  set2.InsElem(1);
  set2.InsElem(2);
  set3 = set1 * set2;
  // expSet = {1, 2}
  expSet.InsElem(1);
  expSet.InsElem(2);

  EXPECT_EQ(expSet, set3);
}

TEST(TSet, can_intersect_two_sets_of_non_equal_size)
{
  const int size1 = 5, size2 = 7;
  TSet set1(size1), set2(size2), set3(size1), expSet(size2);
  // set1 = {1, 2, 4}
  set1.InsElem(1);
  set1.InsElem(2);
  set1.InsElem(4);
  // set2 = {0, 1, 2, 4, 6}
  set2.InsElem(0);
  set2.InsElem(1);
  set2.InsElem(2);
  set2.InsElem(4);
  set2.InsElem(6);
  set3 = set1 * set2;
  // expSet = {1, 2, 4}
  expSet.InsElem(1);
  expSet.InsElem(2);
  expSet.InsElem(4);

  EXPECT_EQ(expSet, set3);
}

TEST(TSet, check_negation_operator)
{
  const int size = 4;
  TSet set(size), set1(size), expSet(size);
  // set1 = {1, 3}
  set.InsElem(1);
  set.InsElem(3);
  set1 = ~set;
  // expSet = {0, 2}
  expSet.InsElem(0);
  expSet.InsElem(2);

  EXPECT_EQ(expSet, set1);
}

TEST(TSet, negative_universe_size_throws)
{
  EXPECT_ANY_THROW(TSet set(-1));
}

TEST(TSet, zero_power_set_is_empty_and_supports_operations)
{
  TSet empty(0), copy(empty);

  EXPECT_EQ(0, empty.GetMaxPower());
  EXPECT_EQ(empty, copy);
  EXPECT_EQ(empty, ~empty);
  EXPECT_ANY_THROW(empty.IsMember(0));
  EXPECT_ANY_THROW(empty.InsElem(0));
  EXPECT_ANY_THROW(empty.DelElem(0));
}

TEST(TSet, member_operations_check_index_range)
{
  TSet set(5);

  EXPECT_ANY_THROW(set.IsMember(-1));
  EXPECT_ANY_THROW(set.IsMember(5));
  EXPECT_ANY_THROW(set.InsElem(-1));
  EXPECT_ANY_THROW(set.InsElem(5));
  EXPECT_ANY_THROW(set.DelElem(-1));
  EXPECT_ANY_THROW(set.DelElem(5));
}

TEST(TSet, copy_constructor_creates_independent_set)
{
  TSet original(8), copy(original);
  original.InsElem(7);
  copy.InsElem(2);

  EXPECT_EQ(0, original.IsMember(2));
  EXPECT_EQ(1, original.IsMember(7));
  EXPECT_EQ(1, copy.IsMember(2));
  EXPECT_EQ(0, copy.IsMember(7));
}

TEST(TSet, operators_with_element_do_not_modify_source_set)
{
  TSet source(6), withElement(6), withoutElement(6);
  source.InsElem(1);
  source.InsElem(4);

  withElement = source + 5;
  withoutElement = source - 1;

  EXPECT_EQ(1, withElement.IsMember(5));
  EXPECT_EQ(1, withElement.IsMember(1));
  EXPECT_EQ(0, withoutElement.IsMember(1));
  EXPECT_EQ(1, withoutElement.IsMember(4));
  EXPECT_EQ(0, source.IsMember(5));
  EXPECT_EQ(1, source.IsMember(1));
}

TEST(TSet, removing_missing_element_and_out_of_range_element)
{
  TSet set(5);
  set.InsElem(3);

  EXPECT_NO_THROW(set = set - 2);
  EXPECT_EQ(1, set.IsMember(3));
  EXPECT_ANY_THROW(set - 5);
  EXPECT_ANY_THROW(set - (-1));
  EXPECT_EQ(1, set.IsMember(3));
}

TEST(TSet, set_operations_support_both_operand_orders_for_different_lengths)
{
  TSet small(3), large(40), united(40), intersected(40);
  small.InsElem(0);
  small.InsElem(2);
  large.InsElem(1);
  large.InsElem(2);
  large.InsElem(39);
  united.InsElem(0);
  united.InsElem(1);
  united.InsElem(2);
  united.InsElem(39);
  intersected.InsElem(2);

  EXPECT_EQ(united, small + large);
  EXPECT_EQ(united, large + small);
  EXPECT_EQ(intersected, small * large);
  EXPECT_EQ(intersected, large * small);
  EXPECT_EQ(40, (small * large).GetMaxPower());
}

TEST(TSet, chained_union_does_not_modify_operands)
{
  TSet a(8), b(8), c(8), expected(8);
  a.InsElem(0);
  b.InsElem(3);
  c.InsElem(7);
  expected.InsElem(0);
  expected.InsElem(3);
  expected.InsElem(7);

  EXPECT_EQ(expected, a + b + c);
  EXPECT_EQ(1, a.IsMember(0));
  EXPECT_EQ(0, a.IsMember(3));
  EXPECT_EQ(0, a.IsMember(7));
}

TEST(TSet, double_complement_returns_original_set)
{
  TSet set(37), restored(37);
  set.InsElem(0);
  set.InsElem(8);
  set.InsElem(36);

  restored = ~~set;

  EXPECT_EQ(set, restored);
  EXPECT_EQ(37, (~set).GetMaxPower());
}

TEST(TSet, can_convert_set_to_bitfield_and_back)
{
  TSet set(8);
  set.InsElem(1);
  set.InsElem(6);

  TBitField bf = set;
  TSet restored(bf);

  EXPECT_EQ(8, bf.GetLength());
  EXPECT_EQ(1, bf.GetBit(1));
  EXPECT_EQ(1, bf.GetBit(6));
  EXPECT_EQ(set, restored);
}

TEST(TSet, stream_roundtrip_preserves_elements_and_power)
{
  TSet source(10), restored(10), empty(4), restoredEmpty(4);
  source.InsElem(1);
  source.InsElem(4);
  source.InsElem(9);

  std::ostringstream output;
  output << source;
  EXPECT_EQ(std::string("{1, 4, 9}"), output.str());

  std::istringstream input("{ 1,4, 9 }");
  input >> restored;
  EXPECT_FALSE(input.fail());
  EXPECT_EQ(source, restored);

  std::istringstream emptyInput("{ }");
  emptyInput >> restoredEmpty;
  EXPECT_FALSE(emptyInput.fail());
  EXPECT_EQ(empty, restoredEmpty);
}

TEST(TSet, invalid_stream_input_sets_failbit_and_keeps_value)
{
  TSet set(5);
  set.InsElem(2);
  std::istringstream input("{1, x}");

  input >> set;

  EXPECT_TRUE(input.fail());
  EXPECT_EQ(1, set.IsMember(2));
  EXPECT_EQ(0, set.IsMember(1));
}
