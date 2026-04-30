// Fill out your copyright notice in the Description page of Project Settings.


#include "SpartaGameMode.h"
#include "Dron.h"
#include "DronController.h"

ASpartaGameMode::ASpartaGameMode()
{
	DefaultPawnClass = ADron::StaticClass();
	PlayerControllerClass = ADronController::StaticClass();
}
