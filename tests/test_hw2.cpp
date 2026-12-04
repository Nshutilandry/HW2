#include <gtest/gtest.h>

#include <sstream>

#include "duration.h"
#include "playlist.h"

TEST(DurationTest, DefaultsToZero) {
    const Duration duration;

    EXPECT_EQ(duration.total_seconds(), 0);
}

TEST(DurationTest, CarriesSecondsIntoMinutes) {
    const Duration duration(1, 65);

    EXPECT_EQ(duration.total_seconds(), 125);
    EXPECT_EQ(duration, Duration(2, 5));
}

TEST(DurationTest, ClampsNegativeTotalToZero) {
    const Duration duration(0, -1);

    EXPECT_EQ(duration.total_seconds(), 0);
    EXPECT_EQ(duration, Duration());
}

TEST(DurationTest, AddsDurations) {
    const Duration total = Duration(3, 42) + Duration(4, 5);

    EXPECT_EQ(total, Duration(7, 47));
}

TEST(DurationTest, StreamsWithTwoDigitSeconds) {
    std::ostringstream output;
    output << Duration(4, 5);

    EXPECT_EQ(output.str(), "4:05");
}

TEST(PlaylistTest, ClampsCapacityBelowOneToOne) {
    Playlist playlist(0);

    EXPECT_TRUE(playlist.add_track({"Only track", Duration(1, 0)}));
    EXPECT_FALSE(playlist.add_track({"Overflow", Duration(1, 0)}));
}

TEST(PlaylistTest, RejectsEmptyTitleWithoutChangingSize) {
    Playlist playlist(2);

    EXPECT_FALSE(playlist.add_track({"", Duration(1, 0)}));
    EXPECT_EQ(playlist.size(), 0);
}

TEST(PlaylistTest, RejectsTrackWhenFull) {
    Playlist playlist(1);

    ASSERT_TRUE(playlist.add_track({"First", Duration(1, 0)}));
    EXPECT_FALSE(playlist.add_track({"Second", Duration(2, 0)}));
    EXPECT_EQ(playlist.size(), 1);
}

TEST(PlaylistTest, AddsLengthsAndFindsTrack) {
    Playlist playlist(2);
    ASSERT_TRUE(playlist.add_track({"First", Duration(3, 42)}));
    ASSERT_TRUE(playlist.add_track({"Second", Duration(4, 5)}));

    EXPECT_EQ(playlist.total_length(), Duration(7, 47));

    const Track* found = playlist.find_track("Second");
    ASSERT_NE(found, nullptr);
    EXPECT_EQ(found->title, "Second");
    EXPECT_EQ(found->length, Duration(4, 5));
}

TEST(PlaylistTest, ReturnsNullForMissingTitle) {
    Playlist playlist(1);

    EXPECT_EQ(playlist.find_track("Missing"), nullptr);
}
