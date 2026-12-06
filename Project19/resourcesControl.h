#pragma once


namespace Project19 {

    using namespace System;
    using namespace System::IO;
    using namespace System::Collections;

    enum ResourcesDirectoryType {
        RES_BACKGROUND_PATH,
        RES_VICTORY_PATH,
        RES_DEFEAT_PATH,
        RES_ICON_PATH,
    };

    String^ GetResourcesBaseDirectory();

    String^ GetResourcesDirectory(ResourcesDirectoryType type);


    String^ GetTextFilesBaseDirectory();

    String^ GetUserInfoDirectory();


    Void WriteUserFile(int campaignWins, int campaignDefeats, int customWins, int customDefeats);

    array<int>^ ReadUserFile();
}