#include <gtest/gtest.h>
#include"ik-tests.h"


// Demonstrate some basic assertions.
TEST(HelloTest, BasicAssertions) {
  
  leg_data leg_data;

  int res = convert_pos_into_angles(nullptr,&leg_data);
  
  EXPECT_EQ(res,IK_ERR_INVALID_PARAM);
}