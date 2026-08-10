// Copyright Mechanics.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "EnemyInterface.generated.h"

// This class does not need to be modified.
UINTERFACE(MinimalAPI)
class UEnemyInterface : public UInterface
{
	GENERATED_BODY()
};

/**
 * 
 */
class AURA_API IEnemyInterface
{
	GENERATED_BODY()

	// Add interface functions to this class. This is the class that will be inherited to implement this interface.
public:
	/*=0 -> hace que sea una fn virtual pura (significa que no vamos a
	* darle una definicion aca en esta clase. Ahora se considera una clase abstracta
	* y debe derivarse de ella- la calse que la implemente tiene que definir esta fn)
	*/
	virtual void HighlightActor()=0;
	virtual void UnHighlightActor()=0;

};
