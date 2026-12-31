//
// Created by n on 29/10/2026.
//

#ifndef RAYLIB_STG_REPLAYHANDLER_H
#define RAYLIB_STG_REPLAYHANDLER_H
#include <cstdint>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <string>
#include <sys/stat.h>
#include <ctime>

#include "GlobalVariables.h"
#include "InputHandler.h"
#include "ReplayMetadata.h"

class ReplayHandler
{
private:
    static std::string currentReplayPath;
    static std::string replayPath;
    static uint8_t lastInputs;
    static int32_t stepsWithoutChange;
    static std::vector<uint16_t> currentReplayData;
    static bool isReadingFromFile;
    static size_t currentReplayDatumIndex;
    static std::vector<std::string> replayFilePaths;
private:
    static void appendCurrentReplayData(const uint8_t _currentInputs)
    {
        uint16_t newData = _currentInputs + (stepsWithoutChange << 7);
        currentReplayData.emplace_back(newData);
        stepsWithoutChange = 0;
    }

public:
    static void WriteToFile()
    {
        time_t timestamp = time(nullptr);
        tm datetime = *localtime(&timestamp);
        char dateTimeChar[50];
        strftime(dateTimeChar, 50, "%Y-%m-%d_%H-%M-%S", &datetime);
        std::stringstream ss;
        ss << "./userdata/replays/";
        if (WINDOWS_BUILD)
            ss << "windows_";
        else
            ss << "linux_";
        ss << dateTimeChar << ".sceshreplay";
        currentReplayPath = ss.str();
        if (std::ifstream nameTestFile{currentReplayPath})
            for (uint32_t i = 0; i < UINT32_MAX; i++)
            {
                nameTestFile.close();
                nameTestFile.clear();
                std::stringstream ss2;
                ss2 << "./userdata/replays/";
                if (WINDOWS_BUILD)
                    ss2 << "windows_";
                else
                    ss2 << "linux_";
                ss2 << dateTimeChar << "_" << std::to_string(i) << ".sceshreplay";
                currentReplayPath = ss2.str();
                nameTestFile.open(currentReplayPath);
                if (!nameTestFile)
                    break;
            }
        std::ofstream outf{currentReplayPath, std::ios::out | std::ios::binary};
        outf << "";
        outf.close();
        outf.open(currentReplayPath, std::ios::out | std::ios::binary);
        //const uint8_t firstStepsWithoutChange = currentReplayData[0] >> 7;
        //std::cout << "First step without change: " << static_cast<int>(firstStepsWithoutChange) << std::endl;
        //if (false && firstStepsWithoutChange > 0)
        //    currentReplayData[0] = currentReplayData[0] - (1 << 7);

        //First, write continues used.
        auto continuesUsed = static_cast<unsigned char>(GlobalVariables::GetContinues());
        std::cout << "Continues used: " << static_cast<int>(continuesUsed) << std::endl;
        outf.write(reinterpret_cast<const std::ostream::char_type *>(&continuesUsed), sizeof(continuesUsed));
        //Then, write a composite uint8_t comprising stage reached, ending reached, and isArcade bool.
        auto isArcade = GlobalVariables::GetIsArcade();
        uint8_t compositeMetadata =
            (GlobalVariables::GetCurrentStageIndex())
        &   ~(1 << 2) & ~(1 << 3) & ~(1 << 4) & ~(1 << 5) & ~(1 << 6) & ~(1 << 7)
        |   ((GlobalVariables::GetEndingReached()) << 2)
        &   ~(1 << 4) & ~(1 << 5) & ~(1 << 6) & ~(1 << 7)
        |   ((isArcade << 4));

        std::cout << "Composite metadata: " << std::to_string(compositeMetadata) << std::endl;
        outf.write(reinterpret_cast<const std::ostream::char_type *>(&compositeMetadata), sizeof(uint8_t));
        //If in Practice Mode, write the starting stage and phase.
        if (!isArcade) {
            auto startingStage = GlobalVariables::GetLastStartingStageIndex();
            auto startingPhase = GlobalVariables::GetLastStartingPhaseIndex();
            outf.write(reinterpret_cast<std::istream::char_type *>(&startingStage), sizeof(uint8_t));
            outf.write(reinterpret_cast<std::istream::char_type *>(&startingPhase), sizeof(uint8_t));
        }
        //Finally, write the score.
        auto score = ScoreHandler::GetScore();
        std::cout << "Score: " << static_cast<int>(score) << std::endl;
        outf.write(reinterpret_cast<const std::ostream::char_type *>(&score), sizeof(uint32_t));
        for (uint16_t newData : currentReplayData)
        {
            outf.write(reinterpret_cast<const char*>(&newData), sizeof(newData));
        }
        std::cout << "Replay written! Data points: " << currentReplayData.size() << std::endl;

        outf.close();
    }

    static bool DoesReplayExist(const uint16_t _replayIndex)
    {
        if (replayFilePaths.empty())
        {
            std::cout << "There are no replay files!" << std::endl;
            return false;
        }
        const auto& tempReplayPath = replayFilePaths.at(_replayIndex);
        std::cout << "Replay path: " << tempReplayPath << std::endl;
        std::ifstream inf{tempReplayPath, std::ios::in | std::ios::binary};
        if (inf.fail())
        {
            inf.close();
            std::cerr << "Replay file could not be opened!" << std::endl;
            return false;
        }
        std::cout << "File exists: " << tempReplayPath << std::endl;
        inf.close();
        return true;
    }

    static ReplayMetadata ReadReplayMetadata(const uint16_t _replayIndex)
    {
        if (!DoesReplayExist(_replayIndex))
            return {{}, {}, {}, {}, {}};
        std::ifstream inf{replayFilePaths.at(_replayIndex), std::ios::in | std::ios::binary};
        return ReadReplayMetadata(&inf);
    }


    static ReplayMetadata ReadReplayMetadata(std::ifstream* inf)
    {
        //First, read continues used.
        std::ifstream::char_type continuesUsed;
        inf->read(&continuesUsed, sizeof(unsigned char));
        //Next, read a composite uint8_t comprising stage reached, ending reached, and isArcade bool.
        std::ifstream::char_type compositeMetadataRaw;
        inf->read(&compositeMetadataRaw, sizeof(uint8_t));
        const auto compositeMetadata = static_cast<uint8_t>(compositeMetadataRaw);
        const uint8_t stageReached = (compositeMetadata)
        &   ~(1 << 2) & ~(1 << 3) & ~(1 << 4) & ~(1 << 5) & ~(1 << 6) & ~(1 << 7);
        const uint8_t endingReached = (compositeMetadata >> 2)
        &   ~(1 << 2) & ~(1 << 3) & ~(1 << 4) & ~(1 << 5) & ~(1 << 6) & ~(1 << 7);
        const bool isArcade = (compositeMetadata) & (1 << 4);
        uint8_t startingStage = 0;
        uint8_t startingPhase = 0;
        //If in Practice Mode, read the starting stage and phase.
        if (!isArcade) {
            inf->read(reinterpret_cast<std::istream::char_type *>(&startingStage), sizeof(uint8_t));
            inf->read(reinterpret_cast<std::istream::char_type *>(&startingPhase), sizeof(uint8_t));
        }
        std::cout << "Composite read!!!! Stage: " << std::to_string(stageReached) << " Ending: " << std::to_string(endingReached) << " isArcade: " << std::to_string(isArcade);

        //Finally, read score.
        uint32_t score;
        inf->read(reinterpret_cast<std::istream::char_type*>(&score), sizeof(uint32_t));
        std::cout << "Read metadata! " << "C: " << static_cast<int>(continuesUsed) << " ST: " << static_cast<int>(stageReached) << std::endl;
        return ReplayMetadata{continuesUsed, stageReached, endingReached, isArcade, score, startingStage, startingPhase};
    }


    static void ReadFromFile(const uint16_t _replayIndex)
    {
        currentReplayDatumIndex = 0;
        currentReplayData.clear();
        if (!DoesReplayExist(_replayIndex))
        {
            currentReplayData.emplace_back(128);
            return;
        }
        currentReplayPath = replayFilePaths.at(_replayIndex);
        std::ifstream inf{currentReplayPath, std::ios::in | std::ios::binary};
        isReadingFromFile = true;
        auto replayMetadata = ReadReplayMetadata(&inf);

        GlobalVariables::SetContinuesReplay(replayMetadata.GetContinuesUsed());
        GlobalVariables::SetIsArcade(replayMetadata.GetIsArcade());
        const size_t dataPointCount = std::filesystem::file_size(currentReplayPath) / sizeof(uint16_t);
        currentReplayData.resize(dataPointCount + 1);
        std::cout << "Replay data point count: " << dataPointCount << std::endl;
        uint16_t readData = 0;
        std::string strInput{};
        size_t i = 0;
        while (true)
        {
            if (inf.eof())
                break;
            std::ifstream::char_type thing;
            inf.read(&thing, 1);
            if (inf.eof())
                break;
            auto low = static_cast<uint8_t>(thing);
            inf.read(&thing, 1);
            if (inf.eof())
                break;
            auto high = static_cast<uint8_t>(thing);

            readData = (low) | (high << 8);
            //readData = low * 2 + high;
            //uint8_t low = inf.read(reinterpret_cast<std::istream::char_type *>(&low), 1).get();
            //uint8_t high = inf.read(reinterpret_cast<std::istream::char_type *>(&low), 1).get();
            //readData = low | (high << 8);
            //readData = inf.read(reinterpret_cast<char*>(&readData), sizeof(readData)).get();
            if (inf.eof())
                break;
            currentReplayData[i] = readData;
            i++;
        }
        inf.close();
        readStep();
        std::cout << "Current replay data size: " << currentReplayData.size() << std::endl;
        //while (std::get())
        //  std::cout << strInput << '\n';
        currentReplayData.emplace_back(128);
    }
    static void RestartReplay() {
        currentReplayDatumIndex = 0;
        stepsWithoutChange = 0;
        readStep();
    }

private:
    static void recordStep()
    {
        if (isReadingFromFile)
            return;

        const uint8_t currentInputs = (InputHandler::CheckInputsDown(INPUT_LEFT) << 0) |
            (InputHandler::CheckInputsDown(INPUT_RIGHT) << 1) |
            (InputHandler::CheckInputsDown(INPUT_UP) << 2) |
            (InputHandler::CheckInputsDown(INPUT_DOWN) << 3) |
            (InputHandler::CheckInputsDown(INPUT_FOCUS) << 4) |
            (InputHandler::CheckInputsDown(INPUT_HYPER) << 5) |
            (InputHandler::CheckInputsDown(INPUT_FIRE) << 6);
        GlobalVariables::SetCurrentReplayInputs(currentInputs);
        if (currentInputs != lastInputs || stepsWithoutChange == 511)
        {
            appendCurrentReplayData(lastInputs);
            lastInputs = currentInputs;
        }
        stepsWithoutChange++;
    }

    static void readStep() {
        ///TODO!!
        if (stepsWithoutChange-- <= 1 && currentReplayDatumIndex < currentReplayData.size()) {
            GlobalVariables::SetCurrentReplayInputs(currentReplayData.at(currentReplayDatumIndex));
            stepsWithoutChange = (currentReplayData.at(currentReplayDatumIndex) >> 7);
            currentReplayDatumIndex++;
        }
    }
public:
    static void FindReplayFiles()
    {
        // This structure would distinguish a file from a
        // directory
        struct stat sb{};
        std::vector<std::string> returnVector{};
        // Looping until all the items of the directory are
        // exhausted
        for (const auto& entry : std::filesystem::directory_iterator(replayPath)) {

            // Converting the path to const char * in the
            // subsequent lines
            std::string outfilename_str = entry.path().string();
            const char* path = outfilename_str.c_str();

            // Testing whether the path points to a
            // non-directory or not If it does, displays path
            if (stat(path, &sb) == 0 && !(sb.st_mode & S_IFDIR))
            {
                if (outfilename_str.substr(outfilename_str.length() - 12) != ".sceshreplay")
                    continue;
                returnVector.emplace_back(outfilename_str);
            }
        }
        replayFilePaths = returnVector;
    }

    static void StopReadingFromFile() {
        isReadingFromFile = false;
        Init();
    }
    static void Init()
    {
        if (!isReadingFromFile) {
            currentReplayData.clear();
            stepsWithoutChange = 0;
        } else {
            RestartReplay();
        }
        std::filesystem::create_directory("./userdata/replays");
        replayPath = "./userdata/replays/";
        FindReplayFiles();
        /*std::ofstream outf{filePath, std::ios::out};
        // If we couldn't open the output file stream for writing
        if (!outf)
        {
            // Print an error and exit
            std::cerr << "Uh oh, " << filePath.c_str() << " could not be opened for writing!\n";
            outf.close();
        }
        outf.close();*/
    }

    static void DoStep() {
        if (!isReadingFromFile)
            recordStep();
        else
            readStep();
    }


    static void FinishReplay()
    {
        WriteToFile();
    }

    static std::vector<std::string> *GetReplayFilePaths() {
    return &replayFilePaths;
    };

    static bool GetIsReadingFromFile() {
        return isReadingFromFile;
    }
};
#endif //RAYLIB_STG_REPLAYHANDLER_H