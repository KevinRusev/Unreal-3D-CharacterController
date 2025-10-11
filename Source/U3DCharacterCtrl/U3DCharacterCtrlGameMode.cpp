// Copyright Epic Games, Inc. All Rights Reserved.

#include "U3DCharacterCtrlGameMode.h"
#include "U3DCharacterCtrlCharacter.h"
#include "UObject/ConstructorHelpers.h"

AU3DCharacterCtrlGameMode::AU3DCharacterCtrlGameMode()
{
	// set default pawn class to our Blueprinted character
	static ConstructorHelpers::FClassFinder<APawn> PlayerPawnBPClass(TEXT("/Game/ThirdPerson/Blueprints/BP_ThirdPersonCharacter"));
	if (PlayerPawnBPClass.Class != NULL)
	{
		DefaultPawnClass = PlayerPawnBPClass.Class;
	}
}
