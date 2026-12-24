# RLS — Samp Real Life (open.mp)

Мод для open.mp: полиция и армия, мафии и банды, работы, дома, бизнесы, гонки и пейнтбол.

Это переработка мода **RLS**. Разработчик и создатель исходного мода — **Rustam Rich** ([паблик](https://vk.com/rustam_rich_public)).

## Технологии

- [open.mp](https://open.mp) 1.6.7.3218
- MySQL (pBlueG, R41-4) — все данные в базе, без `.ini`
- samp_bcrypt — пароли, PIN админа и ключ IP хранятся только хешами
- Pawn.CMD, sscanf2, mdialog
- YSI (`y_hooks`, `y_iterate`)
- streamer, Pawn.RakNet, rakcheat, rustext, crashdetect

## Структура проекта

```
gamemodes/
  rls.pwn      подключает библиотеки и остальные файлы
  data/        константы, переменные, таблицы
  core/        логика и события сервера
  modules/     аккаунты, авторизация, недвижимость, хранилище
  commands/    команды: admin, faction, job, player, property, vehicle
  dialogs/     диалоги по темам
sql/
  rls_schema.sql   таблицы и начальные данные
refactor/          архитектура, список изменений, план проверки
```

Исходники `.pwn` и `.inc` сохранены в кодировке **Windows-1251** с переводами строк LF. Редактор должен сохранять их так же, иначе русский текст в игре испортится.

## Установка

### 1. Сервер, плагины и библиотеки
Бинарники (сервер open.mp, плагины, компоненты, скомпилированный `rls.amx`) не лежат в репозитории. Скачайте архив `RLS-server-binaries.zip` из раздела [Releases](https://github.com/iamkovshevoy/RLS-open.mp/releases) и распакуйте его в папку сервера, туда же, где будет `config.json`.

В архиве есть `omp-server.exe`, папки `components/` и `plugins/`, библиотеки `libmariadb.dll`, `log-core.dll`, `amxsscanf.dll` и `gamemodes/rls.amx`.

Для сборки из исходников нужен Pawn-компилятор (community compiler), инклюды лежат в `pawno/include/`.

Порядок плагинов в `config.json`:

```json
"legacy_plugins": ["crashdetect", "streamer", "samp_bcrypt", "mysql", "rustext"]
```

Если в корне есть `server.cfg`, open.mp читает и его. Строка `plugins` в нём перекрывает список из `config.json`.

### 2. База данных
Создайте базу и выполните схему:

```powershell
cmd /c "mysql -u <пользователь> -p <база> < sql\rls_schema.sql"
```

Мод сам таблицы не создаёт. Повторный запуск файла не перезаписывает существующие строки, но и не добавляет новые столбцы в старые таблицы.

### 3. Подключение к базе
Создайте `mysql.ini` в корне сервера, рядом с `omp-server.exe`:

```ini
hostname = 127.0.0.1
username = <пользователь>
password = <пароль>
database = <база>
server_port = 3306
```

Заведите отдельного пользователя MySQL с правами только на эту базу, не используйте `root`.

### 4. Настройка сервера
В `config.json`:
- `pawn.main_scripts` — `["rls 1"]`
- задайте свой RCON-пароль

### 5. Сборка
Из папки `gamemodes`:

```powershell
..\pawno\pawncc.exe rls.pwn -i..\pawno\include -d3 '-;+' -orls.amx
```

### 6. Запуск
```powershell
.\omp-server.exe
```

В логе должны загрузиться все плагины и данные домов, бизнесов и мастерских.

## Авторство

- Исходный мод RLS: **Rustam Rich**.
- Сторонние библиотеки и плагины принадлежат их авторам и распространяются на своих условиях.
