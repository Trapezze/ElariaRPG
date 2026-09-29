# ElariaRPG (UE 4.27)

Минимальный C++ скелет проекта для онбординга. Содержит:
- логирование урона в `ACharacterBase::TakeDamage`
- корректную смерть NPC (отключение коллизии капсулы, рагдолл, автоудаление через таймер)
- простой `AWeaponBase` с нанесением point damage
- `USaveGamePlayerData` для проверки сериализации инвентаря

## Как открыть
1) Распакуйте архив в удобную папку.
2) Убедитесь, что установлен Unreal Engine 4.27.
3) Клик правой кнопкой по `ElariaRPG.uproject` → **Generate Visual Studio project files**.
4) Откройте `.sln` в Visual Studio 2022 и сделайте **Build** (Development Editor, Win64).
5) Запустите проект через Unreal Editor.