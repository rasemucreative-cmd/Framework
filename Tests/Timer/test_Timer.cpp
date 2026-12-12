
#include <gtest/gtest.h>

extern "C" {
    #include <Timer.h>
}

// 1. タイマーを正常に生成できる
TEST(TimerTest, CreateGameTimer)
{
    PtrGameTimer timer = createGameTimer();

    ASSERT_NE(timer, nullptr);

    deleteGameTimer(timer);
}

// 2. 生成直後のDeltaTime
TEST(TimerTest, InitialDeltaTime)
{
    PtrGameTimer timer = createGameTimer();

    ASSERT_NE(timer, nullptr);

    EXPECT_DOUBLE_EQ(getDeltaTime(timer), 0.0);

    deleteGameTimer(timer);
}

// 3. 生成直後のElapsedTime
TEST(TimerTest, InitialElapsedTime)
{
    PtrGameTimer timer = createGameTimer();

    ASSERT_NE(timer, nullptr);

    EXPECT_DOUBLE_EQ(getElapsedTimer(timer), 0.0);

    deleteGameTimer(timer);
}

// 4. 生成直後のFPS
TEST(TimerTest, InitialFPS)
{
    PtrGameTimer timer = createGameTimer();

    ASSERT_NE(timer, nullptr);

    EXPECT_DOUBLE_EQ(getFPSTimer(timer), 0.0);

    deleteGameTimer(timer);
}

// 5. 生成直後の固定DeltaTime
TEST(TimerTest, InitialFixedDeltaTime)
{
    PtrGameTimer timer = createGameTimer();

    ASSERT_NE(timer, nullptr);

    EXPECT_NEAR(getFixedDeltaTime(timer), 1.0 / 60.0, 0.000001);

    deleteGameTimer(timer);
}

// 6. 生成直後の固定ElapsedTime
TEST(TimerTest, InitialFixedElapsedTime)
{
    PtrGameTimer timer = createGameTimer();

    ASSERT_NE(timer, nullptr);

    EXPECT_DOUBLE_EQ(getFixedElapsedTime(timer), 0.0);

    deleteGameTimer(timer);
}

// 7. 生成直後のAccumulator
TEST(TimerTest, InitialAccumulator)
{
    PtrGameTimer timer = createGameTimer();

    ASSERT_NE(timer, nullptr);

    EXPECT_DOUBLE_EQ(getAccumulator(timer), 0.0);

    deleteGameTimer(timer);
}

// 8. 生成直後のInterpolationAlpha
TEST(TimerTest, InitialInterpolationAlpha)
{
    PtrGameTimer timer = createGameTimer();

    ASSERT_NE(timer, nullptr);

    EXPECT_DOUBLE_EQ(getInterpolationAlpha(timer), 0.0);

    deleteGameTimer(timer);
}

// 9. NULLを渡した場合のupdateTimer
TEST(TimerTest, UpdateTimerNull)
{
    EXPECT_EQ(updateTimer(nullptr), 0);
}

// 10. NULLを渡した場合のGetter
TEST(TimerTest, GetterNull)
{
    EXPECT_DOUBLE_EQ(getDeltaTime(nullptr), 0.0);
    EXPECT_DOUBLE_EQ(getElapsedTimer(nullptr), 0.0);
    EXPECT_DOUBLE_EQ(getFPSTimer(nullptr), 0.0);

    EXPECT_DOUBLE_EQ(getFixedDeltaTime(nullptr), 0.0);
    EXPECT_DOUBLE_EQ(getFixedElapsedTime(nullptr), 0.0);
    EXPECT_DOUBLE_EQ(getInterpolationAlpha(nullptr), 0.0);
    EXPECT_DOUBLE_EQ(getAccumulator(nullptr), 0.0);
}

// 11. NULLを渡した場合の固定タイムステップ判定
TEST(TimerTest, FixedUpdateNull)
{
    EXPECT_EQ(hasFixedUpdate(nullptr), 0);
    EXPECT_EQ(consumeFixedUpdate(nullptr), 0);
}

// 12. タイマーの最初の更新
TEST(TimerTest, FirstUpdate)
{
    PtrGameTimer timer = createGameTimer();

    ASSERT_NE(timer, nullptr);

    EXPECT_EQ(updateTimer(timer), 1);

    // 初回更新では基準時刻を設定するため、DeltaTimeは0になる想定
    EXPECT_DOUBLE_EQ(getDeltaTime(timer), 0.0);
    EXPECT_DOUBLE_EQ(getElapsedTimer(timer), 0.0);
    EXPECT_DOUBLE_EQ(getAccumulator(timer), 0.0);

    deleteGameTimer(timer);
}

// 13. 生成直後の固定タイムステップ判定
TEST(TimerTest, HasFixedUpdateInitialState)
{
    PtrGameTimer timer = createGameTimer();

    ASSERT_NE(timer, nullptr);

    EXPECT_EQ(hasFixedUpdate(timer), 0);

    deleteGameTimer(timer);
}

// 14. 固定時間が蓄積されていない場合は消費できない
TEST(TimerTest, ConsumeFixedUpdateWithoutAccumulator)
{
    PtrGameTimer timer = createGameTimer();

    ASSERT_NE(timer, nullptr);

    EXPECT_EQ(consumeFixedUpdate(timer), 0);

    EXPECT_DOUBLE_EQ(getAccumulator(timer), 0.0);
    EXPECT_DOUBLE_EQ(getFixedElapsedTime(timer), 0.0);

    deleteGameTimer(timer);
}

// 15. 固定更新を消費できない場合、補間率は変化しない
TEST(TimerTest, InterpolationAlphaWithoutAccumulator)
{
    PtrGameTimer timer = createGameTimer();

    ASSERT_NE(timer, nullptr);

    EXPECT_EQ(consumeFixedUpdate(timer), 0);

    EXPECT_DOUBLE_EQ(getInterpolationAlpha(timer), 0.0);

    deleteGameTimer(timer);
}

// 16. テスト用時刻を設定できる
TEST(TimerTest, SetTestCurrentTime)
{
    setTimerTestCurrentTime(100.0);

    PtrGameTimer timer = createGameTimer();

    ASSERT_NE(timer, nullptr);

    EXPECT_EQ(updateTimer(timer), 1);
    EXPECT_DOUBLE_EQ(getDeltaTime(timer), 0.0);

    deleteGameTimer(timer);
}

// 17. 時刻の経過によるDeltaTimeの更新
TEST(TimerTest, UpdateDeltaTime)
{
    PtrGameTimer timer = createGameTimer();

    ASSERT_NE(timer, nullptr);

    // 初回更新：基準時刻を100秒に設定
    setTimerTestCurrentTime(100.0);
    EXPECT_EQ(updateTimer(timer), 1);

    // 0.02秒経過させる
    setTimerTestCurrentTime(100.02);
    EXPECT_EQ(updateTimer(timer), 1);

    EXPECT_NEAR(getDeltaTime(timer), 0.02, 0.000001);

    deleteGameTimer(timer);
}

// 18. ElapsedTimeが累積される
TEST(TimerTest, UpdateElapsedTime)
{
    PtrGameTimer timer = createGameTimer();

    ASSERT_NE(timer, nullptr);

    setTimerTestCurrentTime(100.0);
    EXPECT_EQ(updateTimer(timer), 1);

    setTimerTestCurrentTime(100.02);
    EXPECT_EQ(updateTimer(timer), 1);

    setTimerTestCurrentTime(100.05);
    EXPECT_EQ(updateTimer(timer), 1);

    EXPECT_NEAR(getElapsedTimer(timer), 0.05, 0.000001);

    deleteGameTimer(timer);
}

// 19. Accumulatorが経過時間を蓄積する
TEST(TimerTest, UpdateAccumulator)
{
    PtrGameTimer timer = createGameTimer();

    ASSERT_NE(timer, nullptr);

    setTimerTestCurrentTime(100.0);
    EXPECT_EQ(updateTimer(timer), 1);

    setTimerTestCurrentTime(100.02);
    EXPECT_EQ(updateTimer(timer), 1);

    setTimerTestCurrentTime(100.05);
    EXPECT_EQ(updateTimer(timer), 1);

    EXPECT_NEAR(getAccumulator(timer), 0.05, 0.000001);

    deleteGameTimer(timer);
}

// 20. 固定DeltaTimeに達した場合は固定更新が可能になる
TEST(TimerTest, HasFixedUpdateAfterTimeAccumulation)
{
    PtrGameTimer timer = createGameTimer();

    ASSERT_NE(timer, nullptr);

    // 初回更新
    setTimerTestCurrentTime(100.0);
    EXPECT_EQ(updateTimer(timer), 1);

    // 固定DeltaTimeより長い時間を蓄積
    setTimerTestCurrentTime(100.02);
    EXPECT_EQ(updateTimer(timer), 1);

    EXPECT_EQ(hasFixedUpdate(timer), 1);

    deleteGameTimer(timer);
}

// 21. 固定更新を消費できる
TEST(TimerTest, ConsumeFixedUpdateAfterTimeAccumulation)
{
    PtrGameTimer timer = createGameTimer();

    ASSERT_NE(timer, nullptr);

    // 初回更新
    setTimerTestCurrentTime(100.0);
    EXPECT_EQ(updateTimer(timer), 1);

    // 0.02秒を蓄積
    setTimerTestCurrentTime(100.02);
    EXPECT_EQ(updateTimer(timer), 1);

    // 固定更新を1回消費
    EXPECT_EQ(consumeFixedUpdate(timer), 1);

    // Accumulatorは約0.003333秒残る
    EXPECT_NEAR(
        getAccumulator(timer),
        0.02 - (1.0 / 60.0),
        0.000001
    );

    // FixedElapsedTimeは約0.016667秒
    EXPECT_NEAR(
        getFixedElapsedTime(timer),
        1.0 / 60.0,
        0.000001
    );

    // 固定更新を消費した後の補間係数
    EXPECT_NEAR(
        getInterpolationAlpha(timer),
        (0.02 - (1.0 / 60.0)) / (1.0 / 60.0),
        0.000001
    );

    // 固定更新を消費した後は、次の固定更新がまだ可能ではない
    EXPECT_EQ(hasFixedUpdate(timer), 0);

    deleteGameTimer(timer);
}

// 22. 固定更新を2回連続で消費できる
TEST(TimerTest, ConsumeMultipleFixedUpdates)
{
    PtrGameTimer timer = createGameTimer();

    ASSERT_NE(timer, nullptr);

    // 初回更新
    setTimerTestCurrentTime(100.0);
    EXPECT_EQ(updateTimer(timer), 1);

    // 0.04秒を蓄積
    setTimerTestCurrentTime(100.04);
    EXPECT_EQ(updateTimer(timer), 1);

    // 固定更新を2回消費
    EXPECT_EQ(consumeFixedUpdate(timer), 1);
    EXPECT_EQ(consumeFixedUpdate(timer), 1);

    // 固定更新2回分の時間が経過
    EXPECT_NEAR(
        getFixedElapsedTime(timer),
        2.0 / 60.0,
        0.000001
    );

    // 残り時間は約0.006667秒
    EXPECT_NEAR(
        getAccumulator(timer),
        0.04 - (2.0 / 60.0),
        0.000001
    );

    // 3回目の固定更新はまだ実行できない
    EXPECT_EQ(hasFixedUpdate(timer), 0);

    deleteGameTimer(timer);
}

// 23. 固定更新を消費する前の補間係数
TEST(TimerTest, InterpolationAlphaBeforeFixedUpdate)
{
    PtrGameTimer timer = createGameTimer();

    ASSERT_NE(timer, nullptr);

    // 初回更新
    setTimerTestCurrentTime(100.0);
    EXPECT_EQ(updateTimer(timer), 1);

    // 0.01秒を蓄積
    setTimerTestCurrentTime(100.01);
    EXPECT_EQ(updateTimer(timer), 1);

    // 0.01 / (1 / 60) ≒ 0.6
    EXPECT_NEAR(
        getInterpolationAlpha(timer),
        0.01 / (1.0 / 60.0),
        0.000001
    );

    deleteGameTimer(timer);
}

// 24. 1秒未満ではFPSが更新されない
TEST(TimerTest, FPSNotUpdatedBeforeOneSecond)
{
    PtrGameTimer timer = createGameTimer();

    ASSERT_NE(timer, nullptr);

    setTimerTestCurrentTime(100.0);
    EXPECT_EQ(updateTimer(timer), 1);

    setTimerTestCurrentTime(100.5);
    EXPECT_EQ(updateTimer(timer), 1);

    EXPECT_DOUBLE_EQ(getFPSTimer(timer), 0.0);

    deleteGameTimer(timer);
}

// 25. 1秒経過後にFPSが更新される
TEST(TimerTest, FPSUpdatedAfterOneSecond)
{
    PtrGameTimer timer = createGameTimer();

    ASSERT_NE(timer, nullptr);

    // 計測開始
    setTimerTestCurrentTime(100.0);
    EXPECT_EQ(updateTimer(timer), 1);

    // 1秒経過
    setTimerTestCurrentTime(101.0);
    EXPECT_EQ(updateTimer(timer), 1);

    // 2フレーム / 1秒 = 2 FPS
    EXPECT_DOUBLE_EQ(getFPSTimer(timer), 1.0);

    deleteGameTimer(timer);
}

// 26. FPS更新後に次の計測が開始される
// 26. FPS更新後に次の計測が開始される
TEST(TimerTest, FPSRecalculatesAfterOneSecond)
{
    PtrGameTimer timer = createGameTimer();

    ASSERT_NE(timer, nullptr);

    // 計測開始
    setTimerTestCurrentTime(100.0);
    EXPECT_EQ(updateTimer(timer), 1);

    // 1回目のフレーム更新
    setTimerTestCurrentTime(100.5);
    EXPECT_EQ(updateTimer(timer), 1);

    // 2回目のフレーム更新
    setTimerTestCurrentTime(101.0);
    EXPECT_EQ(updateTimer(timer), 1);

    // 2フレーム / 1秒 = 2 FPS
    EXPECT_DOUBLE_EQ(getFPSTimer(timer), 2.0);
    EXPECT_DOUBLE_EQ(getFrameRate(timer), 0.5);

    // 次の計測期間で1回更新
    setTimerTestCurrentTime(101.5);
    EXPECT_EQ(updateTimer(timer), 1);

    // まだ1秒経過していないため、前回のFPSを維持
    EXPECT_DOUBLE_EQ(getFPSTimer(timer), 2.0);
    EXPECT_DOUBLE_EQ(getFrameRate(timer), 0.5);

    // 次の1秒が経過
    setTimerTestCurrentTime(102.0);
    EXPECT_EQ(updateTimer(timer), 1);

    // 2フレーム / 1秒 = 2 FPS
    EXPECT_DOUBLE_EQ(getFPSTimer(timer), 2.0);
    EXPECT_DOUBLE_EQ(getFrameRate(timer), 0.5);

    deleteGameTimer(timer);
}

// 27. 初期フレームレートは0.0
TEST(TimerTest, InitialFrameRate)
{
    PtrGameTimer timer = createGameTimer();

    ASSERT_NE(timer, nullptr);

    EXPECT_DOUBLE_EQ(getFrameRate(timer), 0.0);

    deleteGameTimer(timer);
}

// 28. 1秒経過後にフレームレートが更新される
TEST(TimerTest, FrameRateUpdatedAfterOneSecond)
{
    PtrGameTimer timer = createGameTimer();

    ASSERT_NE(timer, nullptr);

    setTimerTestCurrentTime(100.0);
    EXPECT_EQ(updateTimer(timer), 1);

    setTimerTestCurrentTime(101.0);
    EXPECT_EQ(updateTimer(timer), 1);

    EXPECT_DOUBLE_EQ(getFrameRate(timer), 1.0);

    deleteGameTimer(timer);
}

// 29. FPSとフレームレートの整合性
TEST(TimerTest, FPSAndFrameRateConsistency)
{
    PtrGameTimer timer = createGameTimer();

    ASSERT_NE(timer, nullptr);

    setTimerTestCurrentTime(100.0);
    EXPECT_EQ(updateTimer(timer), 1);

    setTimerTestCurrentTime(101.0);
    EXPECT_EQ(updateTimer(timer), 1);

    const double fps = getFPSTimer(timer);
    const double frameRate = getFrameRate(timer);

    ASSERT_GT(frameRate, 0.0);
    EXPECT_NEAR(fps * frameRate, 1.0, 0.000001);

    deleteGameTimer(timer);
}

// 30. 時間が逆行した場合のDeltaTime
TEST(TimerTest, DeltaTimeWhenClockMovesBackward)
{
    PtrGameTimer timer = createGameTimer();

    ASSERT_NE(timer, nullptr);

    setTimerTestCurrentTime(100.0);
    EXPECT_EQ(updateTimer(timer), 1);

    setTimerTestCurrentTime(99.0);
    EXPECT_EQ(updateTimer(timer), 0);

    EXPECT_DOUBLE_EQ(getDeltaTime(timer), 0.0);
    EXPECT_DOUBLE_EQ(getElapsedTimer(timer), 0.0);
    EXPECT_DOUBLE_EQ(getAccumulator(timer), 0.0);

    deleteGameTimer(timer);
}

// 31. 正常計測後に時間が逆行した場合は状態を維持する
TEST(TimerTest, TimerStatePreservedWhenClockMovesBackward)
{
    PtrGameTimer timer = createGameTimer();

    ASSERT_NE(timer, nullptr);

    // 初回更新
    setTimerTestCurrentTime(100.0);
    EXPECT_EQ(updateTimer(timer), 1);

    // 正常に0.02秒経過
    setTimerTestCurrentTime(100.02);
    EXPECT_EQ(updateTimer(timer), 1);

    const double previousDeltaTime = getDeltaTime(timer);
    const double previousElapsedTime = getElapsedTimer(timer);
    const double previousAccumulator = getAccumulator(timer);

    // 時間が逆行
    setTimerTestCurrentTime(99.0);
    EXPECT_EQ(updateTimer(timer), 0);

    // 逆行前の状態が維持されている
    EXPECT_DOUBLE_EQ(getDeltaTime(timer), previousDeltaTime);
    EXPECT_DOUBLE_EQ(getElapsedTimer(timer), previousElapsedTime);
    EXPECT_DOUBLE_EQ(getAccumulator(timer), previousAccumulator);

    deleteGameTimer(timer);
}

// 32. 時間逆行後に正常な時間へ戻ると更新を再開できる
TEST(TimerTest, TimerResumesAfterClockMovesBackward)
{
    PtrGameTimer timer = createGameTimer();

    ASSERT_NE(timer, nullptr);

    setTimerTestCurrentTime(100.0);
    EXPECT_EQ(updateTimer(timer), 1);

    setTimerTestCurrentTime(100.02);
    EXPECT_EQ(updateTimer(timer), 1);

    // 時間逆行
    setTimerTestCurrentTime(99.0);
    EXPECT_EQ(updateTimer(timer), 0);

    // 前回の正常な時刻を超える
    setTimerTestCurrentTime(100.05);
    EXPECT_EQ(updateTimer(timer), 1);

    EXPECT_NEAR(getDeltaTime(timer), 0.03, 0.000001);
    EXPECT_NEAR(getElapsedTimer(timer), 0.05, 0.000001);

    deleteGameTimer(timer);
}
