# Spore Exclusive Click Fix

[**Скачать .sporemod**](https://github.com/Ruslik31/SporeExclusiveClickFix/releases/latest/download/SporeExclusiveClickFix.sporemod) · [Все версии](https://github.com/Ruslik31/SporeExclusiveClickFix/releases) · [English](README.md)

Исправляет баг в **Spore: Космические приключения**, из-за которого после **Alt+Tab** кнопка подсвечивается и срабатывает в стороне от курсора. При возврате в игру мод пересчитывает координаты мыши. Штатный полноэкранный режим, разрешение и частота обновления сохраняются.

## Установка

1. Закройте Spore и скачайте [SporeExclusiveClickFix.sporemod](https://github.com/Ruslik31/SporeExclusiveClickFix/releases/latest/download/SporeExclusiveClickFix.sporemod).
2. Откройте **Spore ModAPI Easy Installer** из [Launcher Kit](https://launcherkit.sporecommunity.com/) и выберите скачанный файл. Распаковывать его не нужно.
3. Запустите «Космические приключения» через **Spore ModAPI Launcher**. Оставьте включённым полноэкранный режим.

Мод срабатывает автоматически. Для проверки проведите стрелкой по краю кнопки, переключитесь на рабочий стол через **Alt+Tab** и вернитесь в игру. Подождите пару секунд и снова проверьте тот же край.

Если клик всё ещё смещён, нажмите **Ctrl+Shift+C**, введите `fixmouse` и нажмите Enter. В [сообщении об ошибке](https://github.com/Ruslik31/SporeExclusiveClickFix/issues) укажите версию игры, разрешение и строки с `ExclusiveClickFix` из `SporebinEP1\spore_log.txt`.

<details>
<summary>Ручная установка и удаление</summary>

Достаточно одного способа установки. Если устанавливаете вручную, закройте игру и извлеките из [ZIP-архива релиза](https://github.com/Ruslik31/SporeExclusiveClickFix/releases/latest) только `SporeExclusiveClickFix.dll` в папку `mLibs` лаунчера. Если старая версия уже есть, замените её.

Чтобы удалить мод, закройте игру и воспользуйтесь **Spore ModAPI Easy Uninstaller**. При ручной установке удалите только `SporeExclusiveClickFix.dll` из `mLibs`.

</details>

## Совместимость

Нужны Windows, дополнение Galactic Adventures, Spore ModAPI 2.5.588 или новее и штатный полноэкранный режим Direct3D 9. Проверено в Steam-версии 3.1.0.22 при 1920×1080. В других изданиях мод пока не проверяли. ReShade не требуется.

[Сборка и тесты](https://github.com/Ruslik31/SporeExclusiveClickFix/blob/main/BUILD.md) · [GPL-3.0](LICENSE) · [Сторонние библиотеки](THIRD-PARTY-NOTICES.txt)
