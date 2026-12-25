# AGENTS.md

Правила работы с проектом для LLM-агентов. Прочитайте файл целиком до первой правки. Подробности и история изменений лежат в [README.md](README.md), открывайте его по нужному разделу.

**Проект:** SRL 2.0, RP-мод для GTA San Andreas Multiplayer на языке Pawn. Написан в 2013 году под SA-MP 0.3x, перенесён на open.mp, MySQL и модули. Отвечайте владельцу по-русски.

## 1. Главное

1. **Кодировка `.pwn` и `.inc`: Windows-1251, переводы строк CRLF.** Обычный редактор агента читает файл как UTF-8 и портит кириллицу. Правьте через Python (раздел 3).
2. **После каждой правки собирайте мод.** Норма: 0 ошибок и 0 предупреждений.
3. **Не глушите проблемы:** никаких `#pragma warning disable` и `#pragma dynamic`. Исправляйте причину.
4. **Не заводите огромные буферы.** Стек 16 384 байта, запас нужен для хуков и вложенных вызовов.
5. **Не меняйте поведение игры попутно.** Рефакторинг отдельно, исправления и новые функции отдельно.
6. **Не правьте `pawno/include`** без необходимости, это сторонние библиотеки.
7. **Не выводите и не публикуйте секреты:** `mysql.ini`, `rcon_password` из `server.cfg`, данные игроков.
8. **Не говорите «работает», если проверили только сборку.** Пишите, что проверено, а что нет.

## 2. Сборка

Из корня проекта, PowerShell или Git Bash:

```
./pawno/pawncc.exe gamemodes/SRL.pwn -ipawno/include -ogamemodes/SRL.amx -d3 '-;+'
```

- Компилятора нет в репозитории. Возьмите `pawncc.exe` и его DLL из папки `qawno` официальной сборки open.mp и положите в `pawno`.
- `-;+` делает точку с запятой обязательной, `-d3` нужен crashdetect для номеров строк.
- `STRONG_TAGS` включён в `SRL.pwn` до `#include <open.mp>`. Используйте теги open.mp: `WEAPON:`, `KEY:`, `PLAYER_STATE:`, `bool:`.
- Имена длиннее 31 символа компилятор обрезает.
- `SRL.amx` и другие бинарники не коммитьте, они выкладываются в релизы GitHub.

## 3. Как править файлы

```python
from pathlib import Path

path = Path("gamemodes/modules/economy/bank.inc")
text = path.read_bytes().decode("cp1251")

old = "старый фрагмент\r\n"
new = "новый фрагмент\r\n"
assert text.count(old) == 1  # фрагмент найден и он один

path.write_bytes(text.replace(old, new).encode("cp1251"))
```

- Перечитывайте файл прямо перед правкой, чтобы не затереть чужие изменения.
- Работайте с байтами: `read_text` и `write_text` меняют переводы строк.
- Не используйте `sed -i`, а также инструменты Edit и Write для файлов с кириллицей.
- Символов вне cp1251 (эмодзи, `→`, `✓`) в коде быть не может.
- Читать и искать по-русски: `iconv -f cp1251 -t utf-8 файл | grep "текст"`. Английские имена находит обычный `grep -rn`.
- `.md`, `.json` и `.sql` не перекодируйте.

Проверка после правок:

```python
from pathlib import Path

for p in [Path("gamemodes/SRL.pwn"), *Path("gamemodes/modules").rglob("*.inc")]:
    data = p.read_bytes()
    data.decode("cp1251")
    assert data.count(b"\n") == data.count(b"\r\n"), p
```

## 4. Где что лежит

| Путь | Содержимое |
|---|---|
| `gamemodes/SRL.pwn` | подключения, `OnGameModeInit`, `OnGameModeExit`, игровой логики нет |
| `gamemodes/modules/core` | общие данные, константы, функции, античит, проверки, рассылка событий |
| `gamemodes/modules/srl_db.inc` | подключение к MySQL, аккаунты, почта, настройки |
| `gamemodes/modules/player` | регистрация, сохранение, профиль, спавн, GPS |
| `gamemodes/modules/admin` | права, команды, наказания, слежка, редакторы |
| `gamemodes/modules/{vehicle,property,economy,faction,job,activity,social,world}` | игровые системы |
| `sql/srl_test.sql` | схема и начальные данные базы |
| `config.json` | настройки сервера и список плагинов |

**С чего начать поиск**

| Нужно найти | Где |
|---|---|
| поля игрока | `enum E_PLAYER_DATA` в `core/data.inc`, массив `player_info` |
| константы, фракции, работы | `core/defines.inc` |
| цвета | `core/colors.inc` |
| общие функции | `core/utils.inc`, `core/anticheat.inc`, `core/streamer.inc` |
| состав всех модулей | README, раздел 4 |

```bash
grep -rnE '^(CMD:gov|alias:.*"gov")' gamemodes/modules      # команда /gov или её второе имя
grep -rnE 'Dialog(Create|Response)?:BankWithdraw' gamemodes/modules  # диалог: описание, ответ, вызовы
grep -rn '^hook OnPlayerDeath' gamemodes/modules            # подписчики события
```

## 5. Модули и события

Порядок `#include` в `SRL.pwn` важен: в нём же вызываются хуки. Сначала идут `core/colors`, `core/defines`, `srl_db`, `core/data`, `core/utils`, `core/streamer`, `core/anticheat`, `core/checks`, в самом конце `core/timers` и `core/events`. Новый модуль ставьте между ними, рядом со своей группой.

Путь события: rakcheat → проверки в `core/checks.inc` → хуки модулей → основной `public`.

**Хук:**
- Стандартные колбэки хукайте под родными именами. Обёрток вроде `OnSrlPlayerDeath` не создавайте.
- Два имени сокращены из-за лимита в 31 символ: `OnPlayerPickUpDynPickup`, `OnPlayerEnterDynRaceCP`.
- `return 1` передаёт событие дальше. `Y_HOOKS_BREAK_RETURN_0` и `Y_HOOKS_BREAK_RETURN_1` его останавливают.
- В именах своих событий нельзя использовать `CP`, `TD`, `Obj`, `Cmd`, `Act`, `Col`, `Cnt`, `Inv`, `Dyn`, `Upd`. YSI развернёт их в другие слова, и хук **молча** не сработает.

**Свои события:**

| Событие | Когда |
|---|---|
| `OnPlayerReset(playerid)` | вход и выход, сбросить данные игрока |
| `OnSpawnReset`, `OnSpawnForced`, `OnSpawnPlace` `(playerid)` | этапы спавна |
| `OnSecond(hour, minute, second)` | раз в секунду на сервер |
| `OnPlayerSecond(playerid)` | раз в секунду на каждого вошедшего игрока |
| `OnVehicleDriver(playerid, entered_vehicle)` | сел за руль, права проверены |
| `OnPlayerOnFoot(playerid)` | вышел из машины |
| `OnPlayerKill(playerid, killerid)` | смерть от игрока, до выдачи розыска |
| `OnMissionPoint`, `OnWorkPoint` `(playerid)` | чекпоинты заданий и работ |
| `OnPlayerGreet(playerid, word)` | приветствие в чате |

**Шаблон модуля** `gamemodes/modules/activity/example.inc`:

```pawn
#if defined _srl_activity_example_included
	#endinput
#endif
#define _srl_activity_example_included

#include <YSI_Coding\y_hooks>

static example_count[MAX_PLAYERS];



hook OnPlayerReset(playerid)
{
	example_count[playerid] = 0;

	return 1;
}



DialogCreate:Example(playerid)
{
	return Dialog_Open(playerid, Dialog:Example, DIALOG_STYLE_INPUT, "Пример", MSG_ENTER_AMOUNT, BUTTON_OK, BUTTON_CANCEL);
}

DialogResponse:Example(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);


	if(!response)
		return 1;


	if(isnull(inputtext))
		return Dialog_Show(playerid, Dialog:Example);


	SendClientMessage(playerid, CGRADD, "Вы ввели: %.30s", inputtext);


	return 1;
}



CMD:example(playerid, const params[])
{
	if(player_info[playerid][pd_admin_level] < 1)
		return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);


	new target_id;

	if(sscanf(params, "u", target_id))
		return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /example [ID]");


	if(!IsPlayerConnected(target_id))
		return SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND);


	example_count[playerid]++;


	return Dialog_Show(playerid, Dialog:Example);
}
```

В `SRL.pwn`: `#include <../../gamemodes/modules/activity/example>`

## 6. Стиль кода: Pawn-AI

Мод оформлен по правилам [Pawn-AI](https://github.com/M-I-S-T-E-V/Pawn-AI). Перед задачей прочитайте [SKILL.md](https://github.com/M-I-S-T-E-V/Pawn-AI/blob/main/SKILL.md) и [STYLE.md](https://github.com/M-I-S-T-E-V/Pawn-AI/blob/main/STYLE.md) либо локальную копию `../Pawn-AI`, если она есть. Настройки лежат в `pawn-ai.json`. При расхождении главнее этот файл.

**Коротко об именах:**

| Что | Стиль | Пример |
|---|---|---|
| Переменные, в том числе глобальные | `snake_case` без `g_` | `player_info`, `target_id` |
| Enum | `E_…` | `E_PLAYER_DATA` |
| Поля enum | префикс из первых букв enum | `pd_cash`, `hd_owner` |
| Константы | `UPPER_SNAKE_CASE`, числа через `const` | `MSG_NO_ACCESS`, `F_LSPD` |
| Функции и макросы с аргументами | `PascalCase` | `SendFactionMessage`, `PlayerName` |
| Таблицы и столбцы БД | `snake_case` | `wanted_level` |

**Коротко об оформлении:**
- Табуляция, открывающая скобка на новой строке, `if(` без пробела.
- Одно короткое действие в ветке без скобок, на своей строке. Одно условие на `if`.
- Две пустые строки между независимыми блоками, одна после объявлений и перед проверкой только что полученного значения.
- В файле порядок такой: `forward`, данные, хуки и `public`, функции, диалоги (`DialogCreate` сразу перед своим `DialogResponse`), команды.
- Комментарии только `// TODO: текст` и `// log`. Решения объясняйте в ответе владельцу, важные для проекта правила записывайте сюда.
- В форматах `%i`. PVar и SVar не используются.
- «Нет значения» обозначается `-1`: `NO_HOUSE`, `NO_BUSINESS`, `NO_TARGET`, `NO_CAR`. Ноль занят, это настоящий номер.
- Данные одного модуля держите в нём как `static`, общие – в `core/data.inc`.

**Исключения проекта. Не «исправляйте» их:**
- **Пустой ввод проверяйте через `isnull(...)`, а не `text[0] == EOS`** (вместо #20). Пустой ответ диалога приходит как `"\1"`, и сравнение с `EOS` его пропустит.
- **Имя переменной не начинайте с `new`:** `if(new_price)` попадёт под макрос YSI, код молча изменится. Поэтому `sfnews_call_state`, `next_nickname`.
- **Хуки YSI остаются.** Настройка `"als": false` запрещает новые цепочки ALS, а не `hook`.
- Имена `playerid`, `fOffsetX` и другие из сигнатур библиотек и имена итераторов (`Admin`, `FactionMember`) сохраняются.
- `mysql_query` при запуске мода и чтении аккаунта оставлен намеренно, см. раздел 8.
- `&&` в условиях с `else` оставлен там, где разбиение потребовало бы повторить ветку `else`.

## 7. Чем пользоваться

| Задача | Используйте | Не используйте |
|---|---|---|
| Деньги | `GivePlayerMoneyAC` | `GivePlayerMoney` |
| Показать сумму без выдачи | `ShowMoneyChange` | `GameTextForPlayer` |
| Телепорт | `SetPlayerPosAC` | `SetPlayerPos` |
| Здоровье, броня | `SetPlayerHealthAC`, `SetPlayerArmourAC` | `SetPlayerHealth`, `SetPlayerArmour` |
| Оружие | `GivePlayerWeaponAC`, `ResetPlayerWeaponsAC` | родные функции |
| Посадить в машину, высадить | `PutPlayerInVehicleAC`, `RemovePlayerFromVehicleAC` | родные функции |
| Кик | `KickPlayerDelayed` | `Kick` |
| Удалить машину | `RemoveVehicle` | `DestroyVehicle` |
| Чекпоинты | `SetPlayerCP`, `SetPlayerRaceCP`, `DisablePlayerCP`, `DisablePlayerRaceCP` | родные функции |
| 3D-тексты | `Create3DText`, `Update3DText`, `Delete3DText` | `Create3DTextLabel` |
| Пикапы | `CreateDynamicPickup` | `CreatePickup` |
| Диалоги | `Dialog_Show`, `Dialog_Open`, `Dialog_Message` | `ShowPlayerDialog` |
| Имя игрока | `PlayerName(playerid)` | `GetPlayerName` с буфером |
| Действие раз в секунду | `hook OnSecond`, `hook OnPlayerSecond` | новый `SetTimer` |

Родные функции в обход обёрток сбивают античит или оставляют данные удалённой машины.

**Циклы:** `foreach (new i : Player)` вместо перебора до `MAX_PLAYERS`. Есть и узкие итераторы:

| Итератор | Обновление |
|---|---|
| `Admin` | `UpdateAdminMember(playerid)` после смены `pd_admin_level` |
| `FactionMember[]` | `UpdateFactionMember(playerid)` после смены `pd_faction` или `pd_leader` |
| `HouseCar` | `SetHouseCar(house, vehicleid)` |
| `RacePlayer`, `RaceVehicle`, `PaintballPlayer` | модули гонки и пейнтбола |

Не удаляйте элемент из итератора внутри цикла по нему без `Iter_SafeRemove`.

**Команды:**
- Вход в аккаунт, админ-пароль, антифлуд и открытый диалог проверяет `OnPlayerCommandReceived` в `social/chat.inc`. **Уровень админа, фракцию и ранг проверяет сама команда.**
- Аргументы разбирайте через `sscanf`. Второе имя: `alias:команда("имя")`.
- Из кода команда вызывается как `callcmd::имя(playerid, "")`, и общие проверки при этом не выполняются.

**Диалоги:**
- `Dialog_Show`: постоянный текст, описанный в `DialogCreate`.
- `Dialog_Open`: текст собирается на ходу.
- `Dialog_Message`: окно с одной кнопкой, свой обработчик не нужен.
- Для `Dialog_Open` обязателен `DialogResponse:Имя`, даже пустой. Без него окно не откроется.
- Не доверяйте вводу: проверяйте длину `inputtext`, отрицательные числа и то, что игрок всё ещё имеет право на действие.

**Строки:**
- `SendClientMessage` и `GameTextForPlayer` сами принимают формат, отдельный `format` с буфером для них не нужен. **Диалоги формат не принимают:** текст со значениями сначала соберите через `format`.
- Длинный постоянный текст передавайте прямо в вызов, без `strcat`.
- Сообщение в чат ограничено 144 символами. Текст игрока обрезайте: `%.30s`.
- Размер буфера считайте по самому длинному результату.

**Надписи на экране:** стили `GAME_TEXT_NOTICE` (замки, ремень) и `GAME_TEXT_SUBTITLE` (подсказки). Текст только латиницей. Стиль 15 закрывает чат.

**Отложенные ответы** (таймер, запрос, проверка пароля):
- ID освобождается при выходе и сразу достаётся следующему игроку. Передайте `player_session_id[playerid]` вместе с запросом и в ответе проверьте `IsSameSession(playerid, session_id)`. Одного `IsPlayerConnected` мало: через эту дыру можно было войти в чужой аккаунт.
- Не давайте отправить тот же запрос второй раз, пока не пришёл ответ на первый.
- Обе границы индекса проверяйте до обращения к массиву.

## 8. База данных

- Одна база MySQL, `srl_test`. Доступ описан в `mysql.ini`, образец в `mysql.ini.example`. Без базы сервер выключается.
- Запись во время игры асинхронная: `mysql_tquery`. Синхронный `mysql_query` допустим при запуске мода, при чтении одной строки аккаунта и для редких действий: создать, удалить или переименовать аккаунт.
- Строки в запросах экранируйте через `%e` в `mysql_format`.
- Имя столбца в `Account_SetInt` и похожих функциях не экранируется, передавайте только литерал.
- **Пароли** проверяет samp_bcrypt в фоне. Дополнительные аргументы приходят в колбэк сразу после `playerid`, а `success` или `hash_id` последним.
- `Account_Open` занимает один из 4 слотов. Проверяйте результат на `ACC_INVALID` и закрывайте через `Account_Close` на всех путях выхода.

**Данные игрока в сети** меняйте в `player_info`: раз в секунду `PlayerSync_Save` сам запишет изменившиеся поля. `Account_Set…` нужен для игроков не в сети.

**Новое сохраняемое поле игрока (целое число):**

1. `core/data.inc`: поле в `enum E_PLAYER_DATA`.
2. `sql/srl_test.sql`: столбец в `accounts` с `NOT NULL DEFAULT`. Для работающей базы дайте владельцу готовый `ALTER TABLE`.
3. `core/defines.inc`: увеличьте `PS_COUNT` на 1.
4. `player/save.inc`: строка в `PlayerSync_Init` и `SyncInt` в `PlayerSync_Save` с одним и тем же новым номером. Для значений, которые меняются каждую секунду, берите `SyncTick`.
5. `player/save.inc`: сброс в `ResetPlayerData`.
6. `player/register.inc`: чтение в `LoadPlayerAccount`. Если начальное значение отличается от `DEFAULT`, ещё и запись в `RegisterPlayer`.

Пропустите шаг 5, и поле перейдёт следующему игроку с тем же ID. Пропустите шаг 6, и сохранённое значение затрётся при входе.

## 9. Перед сдачей работы

- [ ] Сборка: 0 ошибок, 0 предупреждений.
- [ ] Проверка cp1251 и CRLF прошла.
- [ ] Данные игрока сбрасываются в `OnPlayerReset`.
- [ ] Права проверяются и в команде, и в обработчике диалога.
- [ ] Схема изменилась: обновлён `sql/srl_test.sql` и дан `ALTER TABLE`.
- [ ] Поведение или устройство изменилось: обновлены README и этот файл.
- [ ] Владельцу дан список файлов для переноса на сервер, обычно это `gamemodes/SRL.amx`.

**Проверка запуском.** Запускайте копию сервера в отдельной папке, на другом порту и с копией базы. Рабочую базу и папку владельца не трогайте. Ошибки ищите в `log.txt`, их пишет crashdetect. Отладочный вывод пикапов, меню и кликов включает строка `#define SRL_DEBUG_CALLBACKS` в начале `SRL.pwn`.

## 10. Известные ограничения

- Мод проверен на ботах, с живыми игроками ещё нет.
- `MAILER_URL` в `SRL.pwn` не настроен, письма с кодом не уходят.
- Слотов не больше 200: от `MAX_PLAYERS` зависят размеры массивов.
- Резервных копий базы мод не делает.
