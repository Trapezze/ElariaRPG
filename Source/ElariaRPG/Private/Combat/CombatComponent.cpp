#include "Combat/CombatComponent.h"

#include "GameFramework/Character.h"
#include "Net/UnrealNetwork.h"

#include "WeaponDataAsset.h"
#include "WeaponBase.h"
#include "AttackTraceComponent.h"

UCombatComponent::UCombatComponent()
{
	PrimaryComponentTick.bCanEverTick = false;

	SetIsReplicatedByDefault(true);

	OwnerCharacter = nullptr;
	EquippedWeapon = nullptr;
	DefaultWeaponData = nullptr;

	bAttackInProgress = false;
}

void UCombatComponent::BeginPlay()
{
	Super::BeginPlay();

	OwnerCharacter = Cast<ACharacter>(GetOwner());

	if (!OwnerCharacter)
	{
		UE_LOG(
			LogTemp,
			Error,
			TEXT("CombatComponent: Owner is not ACharacter!")
		);

		return;
	}

    if (OwnerCharacter->HasAuthority() && DefaultWeaponData)
    {
        EquipWeapon(DefaultWeaponData);
    }
}

void UCombatComponent::Attack()
{
	// Пока заглушка.
	// Следующим шагом перенесём сюда существующую Attack-логику.

	UE_LOG(
		LogTemp,
		Log,
		TEXT("CombatComponent::Attack")
	);
}

void UCombatComponent::EquipWeapon(UWeaponDataAsset* WeaponData)
{
    if (!OwnerCharacter)
    {
        UE_LOG(
            LogTemp,
            Warning,
            TEXT("CombatComponent::EquipWeapon - OwnerCharacter is null")
        );

        return;
    }

    if (!WeaponData)
    {
        UE_LOG(
            LogTemp,
            Warning,
            TEXT("CombatComponent::EquipWeapon - WeaponData is null")
        );

        return;
    }

    // Создание оружия выполняет только сервер.
    if (!OwnerCharacter->HasAuthority())
    {
        return;
    }

    if (!WeaponData->WeaponClass)
    {
        UE_LOG(
            LogTemp,
            Warning,
            TEXT("CombatComponent::EquipWeapon - WeaponClass is null")
        );

        return;
    }

    // Если оружие уже есть — удаляем его перед заменой.
    if (EquippedWeapon)
    {
        EquippedWeapon->Destroy();
        EquippedWeapon = nullptr;
    }

    FActorSpawnParameters SpawnParams;
    SpawnParams.Owner = OwnerCharacter;
    SpawnParams.Instigator = OwnerCharacter;

    AWeaponBase* NewWeapon =
        GetWorld()->SpawnActor<AWeaponBase>(
            WeaponData->WeaponClass,
            FVector::ZeroVector,
            FRotator::ZeroRotator,
            SpawnParams
        );

    if (!NewWeapon)
    {
        UE_LOG(
            LogTemp,
            Error,
            TEXT("CombatComponent::EquipWeapon - Failed to spawn weapon")
        );

        return;
    }

    NewWeapon->AttachToComponent(
        OwnerCharacter->GetMesh(),
        FAttachmentTransformRules::SnapToTargetNotIncludingScale,
        WeaponData->EquippedSocketName
    );

    EquippedWeapon = NewWeapon;
    EquippedWeaponData = WeaponData;

    if (UAttackTraceComponent* AttackTrace =
        OwnerCharacter->FindComponentByClass<UAttackTraceComponent>())
    {
        AttackTrace->Damage = WeaponData->Damage;
    }

    UE_LOG(
        LogTemp,
        Log,
        TEXT("[Combat] Equipped %s | Damage %.1f"),
        *WeaponData->WeaponName.ToString(),
        WeaponData->Damage
    );
}

void UCombatComponent::GetLifetimeReplicatedProps(
	TArray<FLifetimeProperty>& OutLifetimeProps
) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(
		UCombatComponent,
		EquippedWeapon
	);
}