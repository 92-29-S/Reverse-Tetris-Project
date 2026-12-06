#include "resourcesControl.h"


namespace Project19 {

    using namespace System;
    using namespace System::IO;
    using namespace System::Collections;

    using namespace std;

    String^ GetResourcesBaseDirectory()
    {
        return "\\Resources";
    }

    String^ GetResourcesDirectory(ResourcesDirectoryType type)
    {
        String^ directory = "";
        switch (type)
        {
        case RES_BACKGROUND_PATH:
            directory = "\\background.jfif";
            break;
        case RES_VICTORY_PATH:
            directory = "\\win_screen.jpg";
            break;
        case RES_DEFEAT_PATH:
            directory = "\\lose_screen.jpg";
            break;
        case RES_ICON_PATH:
            directory = "\\icon.ico";
            break;
        }
        return Directory::GetParent(Environment::CurrentDirectory)->FullName + GetResourcesBaseDirectory() + directory;
    }


    String^ GetTextFilesBaseDirectory()
    {
        return "\\TextResources";
    }

    String^ GetUserInfoDirectory()
    {
        String^ directory = directory = "\\user.txt";
        return Directory::GetParent(Environment::CurrentDirectory)->FullName + GetTextFilesBaseDirectory() + directory;
    }


    Void WriteUserFile(int campaignWins, int campaignDefeats, int customWins, int customDefeats)
    {
        String^ fileName = GetUserInfoDirectory();

        String^ directory = Path::GetDirectoryName(fileName);
        Directory::CreateDirectory(directory);

        StreamWriter^ outFile = gcnew StreamWriter(fileName);

        outFile->WriteLine(campaignWins);
        outFile->WriteLine(campaignDefeats);
        outFile->WriteLine(customWins);
        outFile->WriteLine(customDefeats);

        outFile->Close();
    }


    array<int>^ ReadUserFile()
    {
        array<int>^ statistics = gcnew array<int>(4);

        for (int i = 0; i < 4; i++)
        {
            statistics[i] = 0;
        }

        String^ fileName = GetUserInfoDirectory();

        try
        {
            if (!File::Exists(fileName))
            {
                WriteUserFile(0, 0, 0, 0);
                return statistics;
            }

            StreamReader^ file = File::OpenText(fileName);

            for (int i = 0; i < 4; i++)
            {
                String^ line = file->ReadLine();

                if (line == nullptr) break;

                Int32::TryParse(line, statistics[i]);
            }

            file->Close();
        }
        catch (Exception^)
        {
            WriteUserFile(0, 0, 0, 0);
        }

        return statistics;
    }
}