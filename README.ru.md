# Spore Exclusive Click Fix

[Скачать свежую версию](https://github.com/Ruslik31/SporeExclusiveClickFix/releases/latest) · [English](README.md)

Исправляет смещение кликов и подсветки кнопок после Alt+Tab в Spore: Galactic Adventures. Мод пересчитывает координаты мыши после восстановления полного экрана. Штатный полноэкранный режим, разрешение и частота не меняются.

## Установка

1. Закройте Spore. Нужны **Spore: Galactic Adventures** и [Spore ModAPI Launcher Kit](https://launcherkit.sporecommunity.com/).
2. Скачайте `SporeExclusiveClickFix-v2.0.zip` из Releases. Поместите `SporeExclusiveClickFix.dll` из архива в папку `mLibs` лаунчера. Если старая DLL уже есть, замените её.
3. Запустите игру через ModAPI Launcher. После возврата в игру исправление срабатывает автоматически. Если клики всё ещё смещены, откройте консоль (**Ctrl+Shift+C**) и введите `fixmouse`.

Для удаления закройте игру и уберите из `mLibs` только DLL этого мода.

## Совместимость

Проверено на Windows в Steam-версии Galactic Adventures (3.1.0.22). Другие сборки в игре не проверялись. ReShade не нужен. Исправление работает только в штатном полноэкранном режиме.

## Сборка и тесты

В x86 Native Tools Command Prompt for VS 2022 из папки `src` запустите `build.cmd test`, чтобы проверить мод без игры. Для сборки DLL укажите в `SPORE_SDK` путь к собранному [Spore ModAPI SDK v2.5.588](https://github.com/Spore-Community/Spore-ModAPI/tree/v2.5.588), а в `SPORE_KIT` путь к Launcher Kit. Затем запустите `build.cmd`. Скрипт не устанавливает DLL.
