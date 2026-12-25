# SRL 2013: переход с SA-MP на open.mp

Здесь описано, чем текущий мод отличается от оригинала (`SRL.pwn`, автор Rustam Rich, SA-MP 0.3x): что переделано, зачем, какие ошибки исправлены и что осталось сделать.

> **Главное.** Мод переведён на open.mp, MySQL и модули. Команды, техника и объекты на карте сохранены. Сборка проходит без ошибок и предупреждений. Проверка шла на ботах и настоящей MySQL, **с живым клиентом мод не проверялся**.

## Содержание

1. [Сравнение с оригиналом](#1-сравнение-с-оригиналом)
2. [Установка и запуск](#2-установка-и-запуск)
3. [Библиотеки и плагины](#3-библиотеки-и-плагины)
4. [Архитектура](#4-архитектура)
5. [Команды](#5-команды)
6. [Диалоги](#6-диалоги)
7. [База данных](#7-база-данных)
8. [Безопасность](#8-безопасность)
9. [Исправленные ошибки](#9-исправленные-ошибки)
10. [Оптимизация](#10-оптимизация)
11. [Стиль кода и переименования](#11-стиль-кода-и-переименования)
12. [Что изменилось для игроков и админов](#12-что-изменилось-для-игроков-и-админов)
13. [Как проверялось](#13-как-проверялось)
14. [Известные ограничения](#14-известные-ограничения)
15. [Правила для нового кода](#15-правила-для-нового-кода)
16. [Приложение: команды по модулям](#16-приложение-команды-по-модулям)

---

## 1. Сравнение с оригиналом

| | Оригинал | Сейчас |
|---|---|---|
| Платформа | SA-MP 0.3x | open.mp со строгими тегами (`STRONG_TAGS`) |
| Структура | один файл, 37 555 строк | `SRL.pwn` (215 строк) и 71 файл в `gamemodes/modules` |
| Хранение данных | файлы `.ini` | MySQL, 8 таблиц |
| Пароли | открытым текстом | bcrypt |
| Команды | цепочка `strcmp` в `OnPlayerCommandText` | Pawn.CMD: 288 команд и 29 алиасов |
| Аргументы команд | самописный `strtok` | `sscanf` |
| Диалоги | один `OnDialogResponse` с номерами | mdialog: 293 обработчика с именами |
| Циклы по игрокам и машинам | `foreach2` и перебор всех слотов | `foreach` из YSI и 6 своих итераторов |
| События | всё в одном колбэке | 181 хук YSI в модулях |
| Объекты, пикапы, 3D-тексты, чекпоинты | в основном обычные функции сервера | streamer |
| Временные данные игрока | PVar, около 970 обращений | обычные массивы |
| Античит | `antiattack` и проверки мода | rakcheat (Nex-AC) и проверки мода |
| Админ-пароль | один на всех, записан в коде | у каждого админа свой, в bcrypt |

### Размер главных колбэков

Число строк в самом колбэке. В новой версии остальная логика лежит в хуках модулей.

| Колбэк | Было | Стало | Где теперь логика |
|---|---|---|---|
| `OnPlayerCommandText` | 10 114 | нет | `CMD:` в модулях |
| `OnDialogResponse` | 9 061 | нет | `DialogResponse:` в модулях |
| `OnPlayerPickUpPickup` | 1 784 | нет | 24 хука |
| `OnPlayerStateChange` | 811 | 181 | события `OnVehicleDriver` и `OnPlayerOnFoot` |
| `OnPlayerKeyStateChange` | 521 | 3 | 14 хуков |
| `OnPlayerSpawn` | 483 | 40 | события `OnSpawn…` |
| `OnPlayerText` | 363 | 16 | 3 хука и отдельные функции чата |
| `OnPlayerDeath` | 303 | 18 | 14 хуков |
| `OnPlayerDisconnect` | 139 | 16 | 17 хуков |

### Что сохранено

- **Команды:** в оригинале 318 вместе с алиасами, сейчас 317. Убран только бэкдор `/adminrich1` ([раздел 8](#8-безопасность)).
- **Карта:** те же 560 машин с теми же координатами и те же 896 объектов.
- **Имущество:** 667 домов, 37 бизнесов, 16 заправок, 3 мастерские и 85 зон банд перенесены из `.ini` в SQL.
- **Правила игры:** намеренные отличия перечислены в [разделе 12](#12-что-изменилось-для-игроков-и-админов).

---

## 2. Установка и запуск

### Готовый сервер

В репозитории только исходники. Архивы для запуска под Windows и Linux лежат в [релизах](https://github.com/iamkovshevoy/SRL-2.0-open.mp/releases): в них open.mp, плагины, собранный мод и база. Распакуйте архив, импортируйте `sql/srl_test.sql`, создайте `mysql.ini` и запустите `omp-server.exe`, на Linux `./omp-server`.

Запуск на Linux ещё не проверен. Нужные 32-битные библиотеки перечислены в описании релиза.

### Сборка

Из корня проекта:

```powershell
./pawno/pawncc.exe gamemodes/SRL.pwn -ipawno/include -ogamemodes/SRL.amx -d3 '-;+'
```

- `-;+` включает обязательные точки с запятой. Без этого ключа YSI выдаёт предупреждение.
- `-d3` добавляет отладочные данные, чтобы crashdetect показывал файл и строку ошибки.
- В репозитории на GitHub из `pawno` лежит только `include`. Компилятор `pawncc.exe` с его DLL возьмите из папки `qawno` официальной сборки open.mp и положите в `pawno`.
- Папка `pawno/include` должна лежать рядом с `gamemodes`: от неё считаются пути к модулям.

Компилятор оценивает расход стека в 7 180 байт из 16 384. `#pragma dynamic` не используется.

### База данных

Мод работает с одной базой: `srl_test` на локальном MySQL (XAMPP). Она уже готова: в ней все таблицы, 667 домов, бизнесы, заправки, мастерские, зоны банд и настройки. Выполнять SQL-файлы не нужно.

Чтобы подключить мод, скопируйте [mysql.ini.example](mysql.ini.example) в `mysql.ini` в корне сервера:

```ini
hostname = 127.0.0.1
username = root
database = srl_test
```

Строки `password` здесь нет специально: у `root` в XAMPP пароля нет, а с пустым значением плагин выдаёт ошибку. Если пароль есть, добавьте строку `password = ваш_пароль`.

Когда база недоступна, сервер пишет об этом в консоль и выключается.

**Перенос на другой сервер.** Вся база лежит в одном файле [srl_test.sql](sql/srl_test.sql), импортируйте его через phpMyAdmin. Это начальное состояние без аккаунтов. Если на сервере уже играют, делайте свежий экспорт.

### Первый администратор

1. Зарегистрируйтесь в игре и выйдите с сервера.
2. Выполните запрос со своим ником:

   ```sql
   UPDATE `accounts` SET `admin_level` = 7 WHERE `name` = 'Ваш_Ник';
   ```

3. Сразу зайдите, введите `/alogin` и придумайте админ-пароль.

Остальных админов назначайте командой `/makeadmins`.

### Что переносить на сервер

- `gamemodes/SRL.amx`: с ним работает сервер. `SRL.pwn` и `gamemodes/modules` нужны только для сборки.
- `components`, `plugins`, `config.json` и свой `mysql.ini`.
- Папки `scriptfiles/Files/Logs` и `scriptfiles/Objects` должны существовать, иначе логи и сохранённые объекты не запишутся.

---

## 3. Библиотеки и плагины

### Замены

| Было | Стало |
|---|---|
| `a_samp`, `file`, `float`, `time` | `open.mp` |
| `foreach2` | YSI `y_iterate` |
| `progress` | `progress2` |
| `mxINI`, `dini` | `a_mysql` и свой слой `srl_db.inc` |
| `antiattack` | `rakcheat` |
| `CarStatus` | код внутри мода |
| `Server.inc` | `core/colors.inc` и `core/utils.inc` |

### Что подключено сейчас

| Библиотека | Для чего |
|---|---|
| `open.mp` | основные функции сервера |
| `crashdetect` | сообщения об ошибках выполнения |
| `sscanf2` | разбор аргументов команд |
| `Pawn.CMD` | команды |
| `mdialog` | диалоги |
| `streamer` | объекты, пикапы, 3D-тексты, чекпоинты, иконки |
| YSI `y_iterate`, `y_hooks` | итераторы и хуки |
| `progress2` | полосы на экране |
| `a_mysql`, `samp_bcrypt` | база данных и хеши паролей |
| `rakcheat` | античит Nex-AC |
| `mailer` | письма с кодом, адрес пока не настроен |
| `mxdate` | работа с датами |
| `gametext_plus` | надписи на экране: деньги, уведомления, подсказки |
| `mapfix`, `rustext` | подключены по вашей просьбе для дальнейшей работы |

### Правки в библиотеках и настройках

- **`streamer.inc`:** в трёх объявлениях снят тег у значений по умолчанию, иначе при `STRONG_TAGS` были предупреждения.
- **`mxdate.inc`:** добавлен `const` у строковых параметров.
- **`a_samp.inc` и `a_http.inc`:** короткие прослойки, которые подключают файлы open.mp. Они нужны старым библиотекам.
- **Неиспользуемые include** удалены, в `pawno/include` осталось 202 файла. Среди них есть `YSI_Coding/y_unique` и несколько файлов YSI, которые сейчас не читаются: YSI подключает их сам, когда в моде становится больше хуков или меняются ключи сборки. Не удаляйте их.
- **`config.json`:** заменяет `server.cfg`. Слотов 200 вместо 500, потому что мод и в оригинале рассчитан на 200: игроки с ID от 200 выходили бы за границы массивов. RCON выключен. Если будете его включать, сначала смените пароль.

---

## 4. Архитектура

### Папки

| Папка | Содержимое |
|---|---|
| `core` | общие данные, константы, функции, античит, проверки, рассылка событий |
| `world` | объекты, транспорт, пикапы, 3D-тексты |
| `player` | регистрация, сохранение, профиль, спавн, GPS |
| `admin` | права, команды, наказания, слежка, редакторы |
| `vehicle` | управление, топливо, спидометр |
| `property` | дома, бизнесы, мастерские |
| `economy` | банк, магазины, автосалон, зарплата, донат |
| `faction` | организации |
| `job` | работы |
| `activity` | казино, гонки, пейнтбол, спортзал |
| `social` | чат, телефон, предложения, анимации |

В `SRL.pwn` остались только подключения, запуск и остановка мода. Порядок `#include` в нём важен: в этом же порядке вызываются хуки.

### Все модули

| Модуль | Что делает | Команд | Хуков | Диалогов |
|---|---|---|---|---|
| [activity/casino](gamemodes/modules/activity/casino.inc) | Казино: однорукий бандит и кости | 2 | 8 | 2 |
| [activity/martialarts](gamemodes/modules/activity/martialarts.inc) | Спортзал: стили боя и спарринги | 1 | 5 | 5 |
| [activity/paintball](gamemodes/modules/activity/paintball.inc) | Пейнтбол | 2 | 4 | – |
| [activity/race](gamemodes/modules/activity/race.inc) | Гонки | 2 | 6 | – |
| [admin/access](gamemodes/modules/admin/access.inc) | Вход администратора и командный доступ | 2 | 1 | 3 |
| [admin/accounts](gamemodes/modules/admin/accounts.inc) | Редактор аккаунтов | 1 | – | 22 |
| [admin/bans](gamemodes/modules/admin/bans.inc) | Наказания: бан, кик, варн, мут | 18 | 1 | 3 |
| [admin/commands](gamemodes/modules/admin/commands.inc) | Команды администраторов | 53 | – | – |
| [admin/objects](gamemodes/modules/admin/objects.inc) | Редактор объектов | 1 | 1 | 5 |
| [admin/panel](gamemodes/modules/admin/panel.inc) | Панель администратора и телепорты | 1 | – | 6 |
| [admin/property](gamemodes/modules/admin/property.inc) | Редакторы домов, бизнесов, заправок и мастерских | 11 | – | 32 |
| [admin/spectate](gamemodes/modules/admin/spectate.inc) | Слежка | 12 | 4 | – |
| [core/anticheat](gamemodes/modules/core/anticheat.inc) | Античит: обёртки, проверки, кики | – | 1 | – |
| [core/checks](gamemodes/modules/core/checks.inc) | Общие проверки игрока перед хуками модулей | – | 5 | – |
| [core/colors](gamemodes/modules/core/colors.inc) | Цвета сообщений, текстдравов и меток | – | – | – |
| [core/data](gamemodes/modules/core/data.inc) | Общие данные: переменные, которые используют несколько модулей | – | – | – |
| [core/defines](gamemodes/modules/core/defines.inc) | Константы, тексты и макросы | – | – | – |
| [core/events](gamemodes/modules/core/events.inc) | Колбэки SA-MP: проверки и рассылка событий модулям | – | – | – |
| [core/streamer](gamemodes/modules/core/streamer.inc) | Обёртки стримера: пикапы, чекпоинты, 3D-тексты | – | – | – |
| [core/timers](gamemodes/modules/core/timers.inc) | Секундный таймер сервера и игроков | – | – | – |
| [core/utils](gamemodes/modules/core/utils.inc) | Общие функции: диалоги, строки, расстояния, сообщения | – | – | 1 |
| [economy/autosalon](gamemodes/modules/economy/autosalon.inc) | Автосалоны | 1 | 2 | 6 |
| [economy/bank](gamemodes/modules/economy/bank.inc) | Банк и банкоматы | 4 | 2 | 7 |
| [economy/clothes](gamemodes/modules/economy/clothes.inc) | Одежда и гардероб | 1 | 3 | 4 |
| [economy/donate](gamemodes/modules/economy/donate.inc) | Донат | – | – | 4 |
| [economy/drugs](gamemodes/modules/economy/drugs.inc) | Наркотики | 6 | 1 | – |
| [economy/payday](gamemodes/modules/economy/payday.inc) | Зарплата и налоги | 1 | 1 | – |
| [economy/shops](gamemodes/modules/economy/shops.inc) | Магазины, закусочные, оружие | 6 | 5 | 15 |
| [faction/army](gamemodes/modules/faction/army.inc) | Армия | 3 | 8 | – |
| [faction/bikers](gamemodes/modules/faction/bikers.inc) | Байкеры | 3 | 4 | – |
| [faction/common](gamemodes/modules/faction/common.inc) | Фракции: состав, склады, раздевалка, рация фракций | 9 | 4 | 14 |
| [faction/gangs](gamemodes/modules/faction/gangs.inc) | Банды | 6 | 6 | 6 |
| [faction/gangzones](gamemodes/modules/faction/gangzones.inc) | Территории банд: захват | 3 | – | – |
| [faction/government](gamemodes/modules/faction/government.inc) | Мэрия и выборы | 4 | 6 | 13 |
| [faction/mafia](gamemodes/modules/faction/mafia.inc) | Мафии: бизнес-войны, дипломатия, вымогательство | 9 | 3 | 5 |
| [faction/medics](gamemodes/modules/faction/medics.inc) | Медики | 3 | 6 | 2 |
| [faction/news](gamemodes/modules/faction/news.inc) | Новости: эфиры и объявления | 5 | 9 | 13 |
| [faction/police](gamemodes/modules/faction/police.inc) | Полиция и ФБР | 20 | 9 | 8 |
| [job/bus](gamemodes/modules/job/bus.inc) | Водитель автобуса | 1 | 8 | 1 |
| [job/hotdog](gamemodes/modules/job/hotdog.inc) | Продавец хот-догов | 2 | 2 | – |
| [job/loader](gamemodes/modules/job/loader.inc) | Грузчик | 1 | 5 | 1 |
| [job/mechanic](gamemodes/modules/job/mechanic.inc) | Механик | 4 | 5 | – |
| [job/miner](gamemodes/modules/job/miner.inc) | Шахта | – | 6 | 1 |
| [job/products](gamemodes/modules/job/products.inc) | Развозчик продуктов и топлива | 4 | 2 | – |
| [job/school](gamemodes/modules/job/school.inc) | Автошкола | 3 | 6 | 4 |
| [job/taxi](gamemodes/modules/job/taxi.inc) | Такси | 2 | 5 | 1 |
| [job/trucker](gamemodes/modules/job/trucker.inc) | Дальнобойщик | 4 | 3 | – |
| [player/antidm](gamemodes/modules/player/antidm.inc) | Анти-DM и анти-баннихоп | – | 1 | – |
| [player/gps](gamemodes/modules/player/gps.inc) | GPS и вызов служб | 3 | 1 | 14 |
| [player/needs](gamemodes/modules/player/needs.inc) | Голод, зависимость, алкоголь, туалет | 1 | 2 | – |
| [player/profile](gamemodes/modules/player/profile.inc) | Личное меню, статистика, настройки | 15 | 1 | 22 |
| [player/register](gamemodes/modules/player/register.inc) | Регистрация и авторизация | 1 | 1 | 6 |
| [player/save](gamemodes/modules/player/save.inc) | Сохранение и сброс данных игрока | – | 1 | – |
| [player/security](gamemodes/modules/player/security.inc) | Безопасность аккаунта: пароль, PIN, почта | – | 1 | 8 |
| [player/spawn](gamemodes/modules/player/spawn.inc) | Спавн игрока | – | – | – |
| [property/business](gamemodes/modules/property/business.inc) | Бизнесы и заправки | 6 | 1 | 12 |
| [property/houses](gamemodes/modules/property/houses.inc) | Дома | 12 | 5 | 29 |
| [property/workshops](gamemodes/modules/property/workshops.inc) | Автомастерские и тюнинг | 2 | 1 | 8 |
| [social/anim](gamemodes/modules/social/anim.inc) | Анимации | 1 | 3 | 2 |
| [social/chat](gamemodes/modules/social/chat.inc) | Чаты и антиреклама | 14 | 2 | – |
| [social/offers](gamemodes/modules/social/offers.inc) | Предложения игроков: /use, свадьба, документы | 5 | 1 | – |
| [social/phone](gamemodes/modules/social/phone.inc) | Телефон | 5 | 4 | – |
| [srl_db](gamemodes/modules/srl_db.inc) | Доступ к аккаунтам, почте и настройкам в MySQL | – | – | – |
| [vehicle/control](gamemodes/modules/vehicle/control.inc) | Управление транспортом: двигатель, замки, багажник | 9 | 4 | 4 |
| [vehicle/fuel](gamemodes/modules/vehicle/fuel.inc) | Топливо и заправка | 3 | 1 | – |
| [vehicle/speedometer](gamemodes/modules/vehicle/speedometer.inc) | Спидометр | – | 1 | – |
| [world/interact](gamemodes/modules/world/interact.inc) | Действия по клавишам у точек мира | – | 1 | – |
| [world/labels](gamemodes/modules/world/labels.inc) | Иконки карты, 3D-тексты и меню | – | 1 | – |
| [world/objects](gamemodes/modules/world/objects.inc) | Объекты карты | – | – | – |
| [world/pickups](gamemodes/modules/world/pickups.inc) | Пикапы: загрузка, входы и выходы зданий | – | 1 | 4 |
| [world/vehicles](gamemodes/modules/world/vehicles.inc) | Серверный транспорт: загрузка и группы | – | – | – |

### Хуки

Модуль подписывается на событие сам и обрабатывает только своё:

```pawn
hook OnPlayerDeath(playerid, killerid, WEAPON:reason)
{
	// только то, что относится к этому модулю
	return 1;
}
```

Порядок вызова: rakcheat → общие проверки в [checks.inc](gamemodes/modules/core/checks.inc) → хуки модулей → основной колбэк. Если проверка не прошла (игрок не вошёл, у него мут или его кикнул античит), до модулей событие не доходит.

Стандартные колбэки хукаются под своими именами. У двух имя сокращено, потому что полное не помещается в лимит 31 символ:

- `OnPlayerPickUpDynPickup` = `OnPlayerPickUpDynamicPickup`
- `OnPlayerEnterDynRaceCP` = `OnPlayerEnterDynamicRaceCP`

### Свои события

Для них в open.mp нет готового колбэка:

| Событие | Когда срабатывает |
|---|---|
| `OnPlayerReset(playerid)` | вход и выход: сбросить данные игрока |
| `OnSpawnReset(playerid)` | игрок появился: убрать свои метки и меню |
| `OnSpawnForced(playerid)` | особое место: слежка, пейнтбол, тюрьма, больница, спортзал |
| `OnSpawnPlace(playerid)` | обычное место: дом, затем база организации, иначе гостиница |
| `OnSecond(hour, minute, second)` | раз в секунду на сервер |
| `OnPlayerSecond(playerid)` | раз в секунду на каждого вошедшего игрока |
| `OnVehicleDriver(playerid, entered_vehicle)` | сел за руль, права проверены |
| `OnPlayerOnFoot(playerid)` | вышел из машины |
| `OnPlayerKill(playerid, killerid)` | смерть от игрока, до выдачи розыска |
| `OnMissionPoint(playerid)` | чекпоинт задания |
| `OnWorkPoint(playerid)` | чекпоинт работы |
| `OnPlayerGreet(playerid, word)` | приветствие в чате |

Подробные правила записаны в [AGENTS.md](AGENTS.md), раздел 5.

### Итераторы

| Итератор | Кто в нём | Как обновлять |
|---|---|---|
| `Admin` | админы в сети | `UpdateAdminMember(playerid)` |
| `FactionMember[]` | члены и лидеры организаций в сети | `UpdateFactionMember(playerid)` |
| `RacePlayer` | участники гонки | модуль гонки |
| `RaceVehicle` | машины гонки | убирает машину `RemoveVehicle` |
| `PaintballPlayer` | участники пейнтбола | модуль пейнтбола |
| `HouseCar` | дома, у которых сейчас есть машина | `SetHouseCar` |

---

## 5. Команды

- Ветки `strcmp` стали отдельными `CMD:имя` в своих модулях, вторые имена стали `alias:`.
- Общие проверки (вход в аккаунт, админ-пароль, антифлуд, открытый диалог) стоят в `OnPlayerCommandReceived`.
- Вызовы команд из кода идут напрямую через `callcmd::` (258 мест). В 17 местах имя команды собирается на ходу, там остался `PC_EmulateCommand`.

```pawn
// было
else if(strcmp(cmd, "/demote", true) == 0)
{
	tmp = strtok(cmdtext, idx);
	if(!strlen(tmp)) return SendMe(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /demote [ID]");
	para1 = ReturnUser(tmp);

// стало
CMD:demote(playerid, const params[])
{
	new targetId;
	if(sscanf(params, "u", targetId)) return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /demote [ID]");
```

**Отличия в поведении:**
- Подсказка появляется, если не хватает любого обязательного аргумента. Раньше команда иногда просто молчала.
- Команда, вызванная из кода, не проходит общие проверки повторно и не пишется в лог `CMD:`.

---

## 6. Диалоги

У каждого диалога теперь свой обработчик и понятное имя вместо номера: `4230` → `Login`, `423` → `AdminPanel`, `10000` → `GpsMenu`.

| Функция | Когда используется | Вызовов |
|---|---|---|
| `Dialog_Show` | текст постоянный, описан один раз в `DialogCreate` | 243 |
| `Dialog_Open` | текст собирается на ходу | 192 |
| `Dialog_Message` | простое окно с одной кнопкой | 47 |

- **Обёртки убраны:** `SPD`, его замена `ShowPlayerDialogEx` и флаг открытого диалога. Вместо флага работает `Dialog_IsOpen`.
- **Чужие ответы:** mdialog сам отбрасывает ответ на диалог, который игроку не показывали.
- **Знак `%`:** mdialog сам меняет его на `#`, поэтому 154 ручные замены удалены.
- **Длинные тексты** передаются прямо в вызов, без `strcat` и больших буферов.
- **Выравнивание:** `\\c` в начале строки ставит её по центру, `\\r` прижимает вправо. Это работает в окнах сообщений и ввода длиной до 100 строк.

---

### Надписи на экране (GameText)

Стили 0–6 рисует сама игра, 7–17 – `gametext_plus`. Константы лежат в `core/defines.inc`:

| Константа | Стиль | Для чего |
|---|---|---|
| `GAME_TEXT_MONEY` | 12 | сумма под счётчиком денег, только через `ShowMoneyChange` |
| `GAME_TEXT_NOTICE` | 16 | замки, ремень, шлем: слева под чатом |
| `GAME_TEXT_SUBTITLE` | 17 | подсказки внизу по центру |

- **Деньги:** `ShowMoneyChange(playerid, -500)` только показывает сумму. `GivePlayerMoneyAC` меняет деньги и сам её вызывает.
- **Значения** передаются прямо в вызов, `format` не нужен: `GameTextForPlayer(playerid, "COST: $%i", 5000, GAME_TEXT_SUBTITLE, price)`.
- **Стили 11 и 12** стоят на месте счётчика денег, поэтому `ShowMoneyChange` начинает текст с `~n~`. **Стиль 15** закрывает чат, его лучше не брать.
- **Длинная надпись** убирается раньше времени через `GTP_ClearGameTextForPlayer(playerid, стиль)`.

## 7. База данных

| Таблица | Что хранит | Вместо чего |
|---|---|---|
| `accounts` | аккаунты, баны, хеши паролей | `Files/Players/<ник>.ini` |
| `emails` | занятые адреса почты | `Files/Emails/<почта>.ini` |
| `houses` | дома | `Houses.ini` |
| `garages` | мастерские | `Garages.ini` |
| `fillings` | заправки | `Fillings.ini` |
| `businesses` | бизнесы | `Business.ini` |
| `gangzones` | зоны банд | `Gangzons.ini` |
| `server_data` | настройки, банки фракций, материалы | `Settings.ini`, `FracBank.ini`, `Materials.ini` |

В файлах остались только логи (`Files/Logs`) и сохранённые админом объекты (`Objects`).

### Слой доступа

Работа с аккаунтами вынесена в [srl_db.inc](gamemodes/modules/srl_db.inc):

```pawn
new account = Account_Open(name);
Account_SetInt(account, "admin_level", 0);
Account_Close(account);
```

Настройки сервера читаются через `ServerData_GetInt` и пишутся через `ServerData_SetInt`.

### Когда сохраняются данные

- **В игре:** раз в секунду мод сравнивает поля игрока с последними записанными и отправляет в базу только изменившиеся.
- **Здоровье и время в сети** меняются каждую секунду, поэтому пишутся при спавне, автосохранении и выходе. Таймеры тюрьмы и мута в игре пишутся только при заметном изменении.
- **Запись асинхронная,** сервер её не ждёт. Чтение аккаунта синхронное: одна строка по нику.

### Важно

- **Резервные копии.** Оригинал сам копировал дома и бизнесы в `Files/RezervFiles`. Этого больше нет, настройте регулярный дамп MySQL.
- **Старые аккаунты.** Папка `Files/Players` была пустой, поэтому переносить было нечего. Конвертера старых `.ini` аккаунтов нет.
- **Правка базы вручную.** Меняйте аккаунт, только когда игрок не в сети, иначе мод может перезаписать значение.

---

## 8. Безопасность

| Проблема в оригинале | Что сделано |
|---|---|
| **Бэкдор `/adminrich1`:** любой игрок получал админку 7 уровня | команда удалена |
| Пароли и пин-коды хранились открытым текстом | bcrypt |
| Общий админ-пароль был записан в коде | личный пароль, задаётся при первом `/alogin`; после 3 ошибок кик |
| Введённый пароль RCON попадал в лог | в лог пишется только IP |
| В `/banip` и `/unbanip` можно было передать в консоль лишние аргументы | принимаются только цифры, точки и `*` |
| Имя файла объекта не проверялось, можно было писать вне папки `Objects` | только латинские буквы, цифры, `_` и `-` |

- **SQL-запросы:** текст от игроков экранируется.
- **Античит для админов:** Nex-AC отключается после успешного `/alogin` и включается снова, когда уровень админа меняют через `/makeadmins`.
- **Уровень админа** меняется в игре только через `/makeadmins` и редактор аккаунта, оба доступны с 7 уровня.

Если сервер работал на старой версии, проверьте, не воспользовался ли кто-то бэкдором:

```sql
SELECT `name`, `admin_level` FROM `accounts` WHERE `admin_level` > 0;
```

---

## 9. Исправленные ошибки

### Были в оригинале

**Деньги и имущество**
- `/getpayday`: рабочий получал деньги по счётчику прораба, а не по своему.
- Обмен домами с доплатой от $200 обрывался на середине: вместо ID игрока стояла цена. Деньги и дома уже поменялись, а старые машины оставались.
- Отмычки пропадали после перезахода: сохранялись в `Keys`, а читались из `pKeys`.
- Офлайн-начисление доната показывало старый VIP: читался столбец, в который никто не писал.
- Почти каждый запуск сервера выдавал зарплату и налоги: в переменную часа записывались секунды.

**Таймеры**
- `StopMusic`: каждое проигрывание музыки добавляло вечный таймер.
- `UnSurfCar`: каждая посадка за руль добавляла ещё один таймер.
- Пока у кого-то звонил телефон, секундный таймер сервера обрывался, и до зарплаты и сохранения дело не доходило.
- Ломка начиналась только у одного зависимого игрока за 10 минут.

**Выход за границы массивов**
- `/free` и `/getpayday` использовали ID до проверки, что игрок в сети.
- 11 админ-команд для домов, бизнесов, заправок и мастерских не проверяли введённый номер.
- В 12 местах `format` получал размер больше самого массива.
- Очередь объявлений не проверяла предел в 30 штук. После удаления объявления у следующих оставался чужой автор.
- Причина и жертва преступления могли затереть соседние поля.

**Логика и тексты**
- После гонки брошенные машины не удалялись.
- `GetNearestVehicleDrugs` (сейчас `GetNearestCar`): условие было истинным всегда, исключённые модели не отсеивались.
- `/demote` от агента FBI показывал имя другого игрока.
- На номерах машин было слово `NAME_SERVER` вместо названия сервера.
- Расстояние в GPS считалось неверно: для точки в 50 метрах показывало до 70.
- В правилах сервера не выводилась последняя строка.

### Найдены при ревью и тестах

Здесь я не проверял отдельно, была ли ошибка в оригинале или появилась при переносе:

- Смерть без убийцы обрывала обработку на середине.
- Около 25 диалогов и команд падали, если дома, бизнеса или второго игрока уже нет.
- Выбор скина при регистрации: у женщин выход за границы списка, у мужчин не показывался последний скин.
- При старте загружались номера домашних машин от прошлого запуска, и мод мог удалить чужую машину.
- Война банд: таймер выходил за границы массива, а после ничьей следующая война шла вдвое быстрее.
- Глохла только одна разбитая машина на весь сервер.
- Когда кончалось топливо, машина могла получить состояние дверей от чужой машины.
- Один таксист не на смене обрывал рассылку вызова остальным.
- Переключение игроков в режиме слежки могло зациклиться.
- При законопослушности выше 100 мод менял сытость, а не законопослушность.
- Окно статистики мастерской отправлялось столько раз, сколько мастерских на сервере.
- «Статистика безопасности» обрывалась на 99-м символе.
- Номер удалённой машины передавал новой старое топливо и метку, из-за чего прицеп мог пропасть при респауне.

### Внесены при переносе и исправлены

Эти ошибки сделал я, в текущих исходниках их нет:

- **Сохранение при выключении.** База отключалась раньше, чем шло последнее сохранение.
- **Обмен машинами.** После замены `999` на `-1` код обращался к машине с номером −1.
- **`/sms` по номеру.** В оригинале работало, но сломалось при переводе команд на `sscanf`. Сейчас команда принимает номер, ID и ник.
- **Вход в чужой аккаунт.** Пароль проверяется в фоне, а мод не смотрел, тот ли игрок ещё на этом ID. Второй игрок, занявший ID за доли секунды, входил без пароля. Была в архивах релиза 1.0, скачанных до 25.12.2026.
- **Смена пароля и ключа безопасности** не сохранялась: в базе оставался старый пароль. Была в архивах релиза 1.0, скачанных до 25.12.2026.
- **Сохранение аккаунта.** Первый вариант собирал один большой запрос и занимал слишком много стека. Теперь пишутся только изменившиеся поля.

---

## 10. Оптимизация

| Место | Было | Стало |
|---|---|---|
| `OnPlayerUpdate`, 50 000 вызовов в тесте | 700–760 мс | 500–540 мс |
| Расход стека, оценка компилятора | до 38 996 байт в промежуточной версии | 7 180 байт |
| Нажатие клавиши у дома | перебор 667 домов | одна проверка |
| Подбор пикапа | проверка всех игроков на сервере | только того, кто взял |
| Спидометр | 1600 текстдравов при старте | 8 на каждого игрока в сети |
| Обновление спидометра | вся панель каждые 0,4 с | только изменившееся |
| 3D-тексты складов | рассылка каждые 10 с | только при изменении текста |
| Поиск машины рядом | все слоты | только созданные машины |
| Проверка «это машина дома?» | 667 домов | итератор `HouseCar` |

Сравнения «было» относятся к оригиналу или к ранней версии после переноса. Замеры сделаны на тестовом сервере, под реальным онлайном скорость не измерялась.

**Память и буферы**
- Больше 200 буферов `string[512]` уменьшены до нужного размера.
- 114 лишних копирований строк и 40 буферов удалены.
- Ещё 22 буфера удалены после перехода надписей на `gametext_plus`.
- 63 пустые надписи на экзамене в автошколе удалены: они были пустыми и в оригинале.
- Удалены неиспользуемые функции, переменные, поля и 63 цвета.

**Готовые функции вместо своих**

| Своя функция | Замена |
|---|---|
| `PlayerToPoint` | `IsPlayerInRangeOfPoint` |
| `SendMe`, `SendMes` | `SendClientMessage`, он сам подставляет значения |
| `strreplace` для `%` | не нужна, это делает mdialog |
| `ReturnUser` | `sscanf` с форматом `u` |
| `GetDistanceBetweenPoints`, `GetDistanceBetweenPlayers` | `GetPlayerDistanceFromPoint` |
| создание пикапов через античит | `CreateDynamicPickup` |

Функции с окончанием `AC` (`SetPlayerPosAC`, `GivePlayerMoneyAC`, `SetPlayerHealthAC` и другие) оставлены специально: они запоминают данные для проверок античита.

---

## 11. Стиль кода и переименования

Имена и оформление приведены к правилам [Pawn-AI](https://github.com/M-I-S-T-E-V/Pawn-AI): имена по-английски и по смыслу. Исключения проекта перечислены в [AGENTS.md](AGENTS.md), раздел 6.

| Что | Стиль | Было | Стало |
|---|---|---|---|
| Глобальные | `snake_case` | `PINFO`, `BizzInfo` | `player_info`, `business_info` |
| Переменные модуля | `snake_case` | PVar | `static has_dice` |
| Локальные | `snake_case` | `mashina`, `znachenie`, `para1` | `shop_vehicle`, `value`, `target_id` |
| Поля enum | префикс enum | `pCash`, `pZvezdi` | `pd_cash`, `pd_wanted_level` |
| Константы | `UPPER_CASE` | `NoMoney`, `Skrit` | `MSG_NO_MONEY`, `BUTTON_HIDE` |
| Макросы с аргументами | `PascalCase` | `GN()` | `PlayerName()` |
| Функции | `PascalCase` | `ProxDetector`, `Turyma` | `SendProximityMessage`, `IsPlayerInPrisonZone` |
| Столбцы БД | `snake_case` | `Zvezdi`, `pMestoJail` | `wanted_level`, `jail_place` |

**Другие имена функций, которые могут пригодиться**

| Было | Стало |
|---|---|
| `SetPlayerPos_by_Rich` | `SetPlayerPosAC` |
| `GiveMoney` | `GivePlayerMoneyAC` |
| `ProdalBiznes` | `ResetBusiness` |
| `UronilYashik` | `DropLoaderBox` |
| `Zakon` | `IsPlayerInLawFaction` |
| `IsACop` | `IsPlayerInPoliceOrFbi` |
| `RaceGonka` | `RaceTimer` |
| `PaintBall` | `PaintballTimer` |

**Константы вместо чисел**
- Организации и работы сравниваются по именам: `F_LSPD`, `F_BIKER`, `JOB_BUS`, `JOB_TAXI`.
- «Нет дома», «нет бизнеса», «нет игрока» теперь `-1` с понятным именем (`NO_HOUSE`, `NO_BUSINESS`, `NO_TARGET`), а не `999`. Ноль не подходит: это настоящий номер первого дома и первого игрока.

---

## 12. Что изменилось для игроков и админов

**Игроки**
- Проверка «рядом» стала круглой, раньше это был куб, и по диагонали он доставал дальше. Маленькие радиусы немного увеличены, чтобы не искать точку у банкоматов и входов.
- GPS показывает правильное расстояние.
- После обмена домами или машинами новая машина сразу стоит у дома, перезаход не нужен. При обмене домами топливо и повреждения сохраняются.
- `/sms` принимает номер, ID и ник. Если номера нет или абонент не в сети, приходит сообщение.
- Метка погони у полиции обновляется раз в секунду.
- Навыки оружия за донат действуют сразу, а не после первого выстрела.
- Надписи на экране: суммы показываются под счётчиком денег, замки – слева под чатом, подсказки и цены машин – внизу по центру.

**Админы**
- У каждого свой пароль в `/alogin`, при первом входе его нужно придумать.
- При неверном номере дома или бизнеса команда отвечает «Неверный номер.»
- После `/alogin` античит Nex-AC для админа отключён.

**Владелец сервера**
- Данные хранятся в MySQL, резервные копии настраиваются отдельно.
- Вместо `server.cfg` используется `config.json`.

---

## 13. Как проверялось

1. **Сборка** с `-d3 -;+`: 0 ошибок, 0 предупреждений.
2. **Сравнение версий на ботах.** На отдельной копии сервера с отдельной MySQL старая и новая версии выполняли одно и то же: больше 800 команд, все диалоги, пикапы, чекпоинты, смерти, чат, выход. Журналы действий сравнивались построчно. Так проверялись этапы после разделения на модули; более ранние проверены только сборкой и чтением кода.
3. **Сравнение байт-кода.** После переименования переменных и функций он совпал со старым, то есть логика не изменилась. Функции, которые вызываются по имени, проверены отдельно.
4. **Сравнение баз.** После переименования столбцов старая база совпала с новой по структуре и данным.

### Что проверить с живым клиентом

- [ ] надписи на экране: не закрывают ли они интерфейс (покупка в магазине, замок машины, автосалон, гонка, слежка админа)
- [ ] регистрация, вход, смена пароля, `/alogin`
- [ ] банкоматы, входы в дома и бизнесы
- [ ] спидометр, топливо, катание на крыше машины
- [ ] сохранение оружия: у ботов сервер возвращает нули
- [ ] эвакуатор и продажа машины
- [ ] гонка, пейнтбол и война банд от начала до конца
- [ ] ложные срабатывания Nex-AC

---

## 14. Известные ограничения

- **Почта не отправляется.** `MAILER_URL` в `SRL.pwn` пустой и в оригинале, и сейчас. Укажите адрес своего скрипта.
- **СМС по номеру бесплатны,** а по ID стоят 50$. Так было в оригинале.
- **Мини-карта:** объект с индексом 16 не создаётся. Это ошибка оригинала, на игру она почти не влияет.
- **Накопленная зарплата** не сохраняется при выходе, как и раньше.
- **Первый `/alogin`:** пока админ не задал пароль, его может задать любой, кто вошёл в этот аккаунт. Поэтому задавайте пароль сразу после назначения.
- **Название сервера** (`NAME_SERVER`) по-прежнему `RP`, как в оригинале.

---

## 15. Правила для нового кода

Правила для LLM-агентов собраны в [AGENTS.md](AGENTS.md).

- Файлы `.pwn` и `.inc` сохраняйте в кодировке **Windows-1251** с переводами строк **CRLF**. `sed -i` портит переводы строк.
- Новый модуль подключайте в `SRL.pwn` после `core`. Готовые колбэки хукайте под их именами.
- В именах своих событий нельзя использовать `CP`, `TD`, `Obj`, `Cmd`, `Act`, `Col`, `Cnt`, `Inv`, `Dyn`, `Upd`: YSI развернёт их в другие слова, и хук молча не сработает.
- Чтобы дальше событие не шло, верните `Y_HOOKS_BREAK_RETURN_0` или `Y_HOOKS_BREAK_RETURN_1`.
- Машины удаляйте через `RemoveVehicle`, а не `DestroyVehicle`: она сбрасывает топливо, замок, груз и оружие в багажнике.
- После смены админки вызывайте `UpdateAdminMember`, после смены организации — `UpdateFactionMember`.
- Временные данные игрока сбрасывайте в `hook OnPlayerReset`.
- Сообщение длиннее 144 символов open.mp не отправит. Текст от игрока ограничивайте, например `%.30s`.
- Размер буфера берите по самому длинному тексту. Постоянный текст передавайте прямо в функцию.
- Для отладки пикапов, меню и кликов добавьте `#define SRL_DEBUG_CALLBACKS` в начало `SRL.pwn`.

---

## 16. Приложение: команды по модулям

В скобках указаны алиасы.

| Модуль | Команды |
|---|---|
| activity/casino | `/coin`, `/newdice` |
| activity/martialarts | `/mystyles` |
| activity/paintball | `/apaint`, `/paintlist` |
| activity/race | `/arace`, `/racelist` |
| admin/access | `/admins`, `/alogin` |
| admin/accounts | `/editchar` |
| admin/bans | `/ban`, `/banip`, `/cmd`, `/deleteaccount` (`/del`), `/freeze`, `/GetBan_Player`, `/kick`, `/mute`, `/offban`, `/prison`, `/sban`, `/skick`, `/slap`, `/unban`, `/unbanip`, `/unfreeze`, `/unwarn`, `/warn` |
| admin/commands | `/a`, `/aad`, `/agiverep`, `/alock`, `/amembers` (`/am`), `/avtom`, `/biz`, `/clearchat` (`/cc`), `/cnn`, `/cnnn`, `/delcar`, `/fixveh`, `/forceskin`, `/fstyle`, `/gethere` (`/gt`), `/givegun`, `/giverub`, `/gmx`, `/goto` (`/g`), `/gotomark`, `/hi`, `/house`, `/hp`, `/makeadmins`, `/makeleader`, `/mark`, `/money`, `/nofuel`, `/noooc`, `/pm`, `/ram`, `/richcas`, `/richmans`, `/saveall`, `/sbiz`, `/serverstat`, `/sethp`, `/setmats`, `/setmodel`, `/setmoney`, `/setname`, `/setskill`, `/setskin`, `/setstat`, `/settime`, `/skin`, `/sp` (`/spawn`), `/spveh`, `/test`, `/tp`, `/uval`, `/veh`, `/weather` |
| admin/objects | `/soe` |
| admin/panel | `/apanel` |
| admin/property | `/asellbiz`, `/asellhouse`, `/asellsbiz`, `/aselltune`, `/redit`, `/setavtom`, `/setbiz`, `/setbizbar`, `/sethome`, `/sethomecar`, `/setsbiz` |
| admin/spectate | `/agetip`, `/bh`, `/getafk`, `/getint`, `/getip`, `/getoffstats`, `/getstats`, `/gm`, `/pgetip`, `/recon` (`/re`, `/ку`), `/reoff`, `/weapons` |
| economy/autosalon | `/nextcar` |
| economy/bank | `/atm`, `/atmbank`, `/pay`, `/transfer` |
| economy/clothes | `/buyodezhda` |
| economy/drugs | `/buydrugs`, `/dropdrugs`, `/dropmats`, `/drugsprice`, `/selldrugs`, `/usedrugs` |
| economy/payday | `/payday` |
| economy/shops | `/buy`, `/buygam`, `/buygun`, `/drink`, `/eat`, `/number` |
| faction/army | `/carm`, `/givemiss`, `/switchskin` |
| faction/bikers | `/hijack`, `/robcar`, `/stealing` |
| faction/common | `/demote`, `/duty`, `/fm`, `/getgun`, `/giverep`, `/lmenu`, `/members`, `/uninviteme`, `/warehouse` |
| faction/gangs | `/gangmenu`, `/getmats`, `/putmats`, `/sellgun`, `/sellkeys`, `/unloading` |
| faction/gangzones | `/capture`, `/sellzone`, `/setgz` |
| faction/government | `/candidates`, `/edcand`, `/free`, `/government` (`/gov`) |
| faction/mafia | `/bizlist`, `/diplomat`, `/gag`, `/mafiawar`, `/mafmenu`, `/tie`, `/transmit`, `/ungag`, `/untie` |
| faction/medics | `/breaking`, `/heal`, `/healaddict` |
| faction/news | `/advertise` (`/ad`), `/ether`, `/etheroff`, `/n`, `/reklama` |
| faction/police | `/arrest`, `/ceject`, `/clear`, `/cput`, `/cuff`, `/escape`, `/find`, `/frisk`, `/ftazer`, `/givecopkeys`, `/jail`, `/mdc`, `/patrul`, `/shield`, `/suspect` (`/su`), `/take`, `/tazer`, `/ticket`, `/uncuff`, `/wanted` |
| job/bus | `/route` |
| job/hotdog | `/hcontract`, `/sellhotdog` |
| job/loader | `/getpayday` |
| job/mechanic | `/gcontract`, `/mcontract`, `/refill`, `/repair` |
| job/products | `/loadfuel`, `/loadprods`, `/sellfuel`, `/sellprods` |
| job/school | `/licenses`, `/pdd`, `/showlicenses` (`/sl`) |
| job/taxi | `/fare`, `/taxiskill` |
| job/trucker | `/tload`, `/tmonitor`, `/tskill`, `/tunload` |
| player/gps | `/cancel`, `/gps`, `/service` (`/c`) |
| player/needs | `/piss` |
| player/profile | `/clist`, `/directory` (`/dir`), `/exit`, `/help`, `/hunger`, `/iznas`, `/menu` (`/mm`, `/donate`), `/myskill`, `/nameoff`, `/nameon`, `/respect`, `/settings`, `/spawnchange`, `/stats`, `/time` |
| player/register | `/viborsdelal` |
| property/business | `/bizlock`, `/bizneslock`, `/bizstats`, `/bpanel`, `/buybiz`, `/sellbiznes` |
| property/houses | `/carpass`, `/changecar`, `/changehouse`, `/fixcar`, `/healme`, `/homeedit`, `/hpanel` (`/hm`, `/home`), `/moveout`, `/open`, `/robhouse`, `/sellcarhouse`, `/showcarpass` |
| property/workshops | `/tinfo`, `/tpanel` |
| social/anim | `/AnimList` (`/anim`) |
| social/chat | `/b`, `/chat`, `/departments` (`/d`), `/do`, `/family` (`/f`), `/fb`, `/id`, `/me`, `/megaphone` (`/m`), `/ooc` (`/o`), `/radio` (`/r`), `/rb`, `/shout` (`/s`), `/try` |
| social/offers | `/divorce`, `/propose`, `/showpass`, `/use`, `/witness` |
| social/phone | `/call`, `/hangup` (`/h`), `/pickup` (`/p`), `/sms` (`/txt`), `/togphone` |
| vehicle/control | `/belt` (`/remen`), `/block`, `/eject`, `/en`, `/enn`, `/lock`, `/mlock`, `/tlock`, `/trunk` |
| vehicle/fuel | `/fill`, `/fillcar`, `/get` |
