cmake_minimum_required(VERSION 3.25)
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

cmake_policy(SET CMP0076 NEW)
project(raylib_stg)
add_executable(raylib_stg src/main.cpp
        include/StepThinker.h
        src/Player.cpp
        include/Player.h
        include/GlobalVariables.h
        src/InputHandler.cpp
        include/InputHandler.h
        include/Bullet.h
        include/SimpleBullet.h
        src/SpriteHandler.cpp
        include/SpriteHandler.h
        include/SimpleBullet1.h
        include/SimpleBullet2.h
        include/SimpleBullet2.h
        include/PoolingVector.h
        include/PhaseHelper.h
        src/TestPhase1.cpp
        include/phases/TestPhase1.h
        include/DamageHandler.h
        src/GlobalVariables.cpp
        include/PlayerBullet.h
        include/GrazeConstants.h
        include/PlayerBullets.h
        src/PlayerBullets.cpp
        include/Enemy.h
        include/SpawnedEnemies.h
        src/SpawnedEnemies.cpp
        include/phases/TestPhase2.h
        include/OrbEnemy1.h
        include/ScoreItem.h
        include/Spawnable.h
        include/ScoreItemHandler.h
        src/ScoreItemHandler.cpp
        include/ScoreHandler.h
        src/ScoreHandler.cpp
        include/HUDHandler.h
        src/HUDHandler.cpp
        include/LifeHandler.h
        src/LifeHandler.cpp
        src/DamageHandler.cpp
        include/GameHandler.h
        src/GameHandler.cpp
        include/phases/DiagonalTankPhase1.h
        include/DiagonalTank.h
        include/Enemy1Base.h
        include/RNGHandler.h
        include/BigEnemy1.h
        include/SimpleBullet3.h
        include/SoundHandler.h
        src/SoundHandler.cpp
        include/GlobalPools.h
        src/GlobalPools.cpp
        include/BackgroundHandler.h
        src/BackgroundHandler.cpp
        include/phases/Phase2.h
        include/PlayerHandler.h
        src/PlayerHandler.cpp
        include/StreetlightEnemy.h
        include/SimpleBullet1Fast.h
        include/Boss.h
        include/phases/Boss1Phase1.h
        include/Boss1.h
        include/Boss1SmallBullet.h
        include/phases/Boss1Phase2.h
        include/phases/Boss1Phase3.h
        include/phases/Boss1Phase4.h
        include/Boss1FastBurstBullet.h
        include/SimpleBullet1Slow.h
        include/EphemeraHandler.h
        include/Ephemera.h
        src/EphemeraHandler.cpp
        include/MenuHandler.h
        include/PauseHandler.h
        src/PauseHandler.cpp
        include/MenuOptions.h
        src/MenuHandler.cpp
        include/SoundData.h
        src/RNGHandler.cpp
        include/ConfigHandler.h
        include/Menus.h
        include/KeyNameDictionary.h
        include/MenuList.h
        include/Stage.h
        include/MainLoopHandler.h
        src/MainLoopHandler.cpp
        include/MainLoop.h
        include/CurrentMainLoopHolder.h
        include/OtherMainLoops.h
        include/phases/Stage2Phase1.h
        include/Enemy1_2Bullet1.h
        include/Enemy1_2Bullet2.h
        include/Enemy1.h
        include/BigEnemy2.h
        include/AcceleratingBullet1.h
        include/phases/Stage2Phase2.h
        include/phases/Stage2Phase3.h
        include/phases/Stage2Phase4.h
        include/phases/Stage2Phase5.h
        include/Boss2.h
        include/phases/Boss2Phase1.h
        include/Boss2Automaton.h
        include/Boss2AutomatonPinkBullet.h
        include/Boss2SmallBullet.h
        include/phases/Boss2Phase2.h
        include/SimpleBullet2VariableSpeed.h
        include/phases/Boss2Phase3.h
        include/phases/Boss2Phase4.h
        include/Boss2Phase4SuperCrossHelper.h
        include/Boss2Phase4SuperCrossSimpleBullet2.h
        include/phases/Boss2Phase5.h
        include/phases/Stage3Phase1.h
        include/Enemy2.h
        include/Enemy2Bullet1.h
        include/Enemy2_2.h
        include/SimpleBullet1VariableSpeed.h
        include/Enemy1_3.h
        include/SimpleBullet2Fast.h
        include/HomingBullet.h
        include/HomingBulletHelper.h
        include/phases/Stage3Phase2.h
        include/Enemy1_4.h
        include/phases/Stage3Phase3.h
        include/phases/Stage3Phase4.h
        include/phases/Stage3Phase5.h
        include/Enemy2Base.h
        include/phases/Boss3Phase1.h
        include/Boss3.h
        include/phases/Boss3Phase2.h
        include/phases/Boss3Phase3.h
        include/phases/Boss3Phase4.h
        include/Boss3Phase3Bullet1.h
        include/AcceleratingBullet2.h
        include/Boss3Phase3Explosive.h
        include/ReplayHandler.h
        src/ReplayHandler.cpp
        include/OtherInputHandlers.h
        include/IInputHandler.h
        src/IInputHandler.cpp
        include/Boss3ColourShiftBullet.h
        include/RadialBullet1.h
        include/phases/Boss3Phase5.h
        include/OtherBackgrounds.h
        include/Background.h
        src/rini.cpp
        include/GameInput.h
        include/GameInput.h
        include/ReplayMetadata.h
        include/ScoreString.h
        include/MusicHandler.h
        src/MusicHandler.cpp
        include/Boss4.h
        include/phases/Boss4Phase1.h
        include/phases/Boss4Phase2.h
        include/Boss4Spawner.h
        include/Boss4SmallBullet1.h
        include/phases/Boss4Phase3.h
        include/Boss4Laser.h
        include/CheckPlayerCollision.h
        include/phases/Boss4Phase4.h
        include/GravityBullet.h
        include/phases/Boss4Phase5.h
        include/Boss4BouncingSpawner.h
        include/Boss4ChainBullet.h
        include/phases/Boss4Phase6.h
        include/Boss4RadialBullet.h
        include/Boss4FakeLaser.h
        include/SongList.h
)

target_sources(raylib_stg
        PUBLIC
        src/main.cpp
)




add_library(raylib STATIC IMPORTED
)
set_target_properties(raylib PROPERTIES
        IMPORTED_LOCATION ${CMAKE_SOURCE_DIR}/lib/libraylib.a
        INTERFACE_INCLUDE_DIRECTORIES ${CMAKE_SOURCE_DIR}/include
        INTERPROCEDURAL_OPTIMIZATION TRUE
)
target_include_directories(raylib_stg PRIVATE ${CMAKE_SOURCE_DIR}/build/external/raylib-master/src)
target_include_directories(raylib_stg PRIVATE ${CMAKE_SOURCE_DIR}/include)
target_include_directories(raylib_stg PRIVATE ${CMAKE_SOURCE_DIR}/include/raylib)
target_link_directories(raylib_stg PRIVATE ${CMAKE_SOURCE_DIR}/lib)

target_link_libraries(raylib_stg PRIVATE libraylib.a)

set_target_properties(raylib_stg PROPERTIES
        OUTPUT_NAME "scesh"
)

add_custom_command(TARGET raylib_stg PRE_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${CMAKE_SOURCE_DIR}/resources/ $<TARGET_FILE_DIR:raylib_stg>/resources/)
add_custom_command(TARGET raylib_stg PRE_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${CMAKE_SOURCE_DIR}/license/ $<TARGET_FILE_DIR:raylib_stg>/license/)

target_compile_options(raylib_stg PRIVATE
        -ffunction-sections
        -fdata-sections
        -march=x86-64
)

if(WIN32)
    message(STATUS "Configuring for Windows")
    target_compile_definitions(raylib_stg PRIVATE WINDOWS_BUILD=true)
    target_link_libraries(raylib_stg PRIVATE winmm)
    add_custom_command(TARGET raylib_stg PRE_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${CMAKE_SOURCE_DIR}/windows-lib/ $<TARGET_FILE_DIR:raylib_stg>/)
    target_link_options(raylib_stg PRIVATE
            -Wl,--gc-sections
            -mwindows
    )
else()
    target_compile_definitions(raylib_stg PRIVATE WINDOWS_BUILD=false)
    target_link_options(raylib_stg PRIVATE
            -Wl,--gc-sections
    )
endif()

target_compile_definitions(raylib_stg PRIVATE DEBUG_BUILD=false)

