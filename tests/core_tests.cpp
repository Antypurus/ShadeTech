#include <core/move.h>
#include <core/platform.h>

#include <gtest/gtest.h>

namespace {

struct MoveTracker
{
    bool moved_into = false;

    MoveTracker() = default;
    MoveTracker(const MoveTracker& /*other*/) {}
    MoveTracker(MoveTracker&& /*other*/) noexcept :
        moved_into(true) {}
};

}

TEST(Platform, ExactlyOnePlatformIsDetected)
{
    EXPECT_EQ(SHD_PLATFORM_WINDOWS + SHD_PLATFORM_LINUX + SHD_PLATFORM_MACOS + SHD_PLATFORM_ANDROID + SHD_PLATFORM_IOS, 1);
}

TEST(Move, LvalueSelectsMoveConstructor)
{
    MoveTracker source;
    const MoveTracker copied(source);
    const MoveTracker moved(::move(source));

    EXPECT_FALSE(copied.moved_into);
    EXPECT_TRUE(moved.moved_into);
}
