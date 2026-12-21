# iwp-private-example — пример закрытого репозитория для IWP

Шаблон для плагинов. Открытая платформа
[InstrumentWorkbench](https://github.com/eXLuckiEr/InstrumentWorkbench) (IWP) подключена как git submodule `iwp/` и зафиксирована на конкретном коммите. Здесь лежат только:

```
iwp-private-example/
├── CMakeLists.txt            # подключает iwp/, говорит ему, где наши плагины и профиль
├── iwp/                      # submodule: открытый IWP (host, SDK, открытые плагины)
├── plugins/device/hello/     # закрытый плагин-пример (SCPI-прибор: *IDN?, MEAS:VOLT?, MEAS:TEMP?)
└── products/example.cmake    # профиль спецсборки: какие открытые и закрытые плагины в неё входят
```

IWP ничего не знает об этом репозитории. Связь односторонняя: отсюда в IWP передаются две
переменные CMake, `IWP_PLUGIN_ROOTS` (наша папка плагинов) и `IWP_PRODUCT_FILE` (наш профиль).
Подробности на стороне IWP: `iwp/docs/private_plugins.md`.

## Начало работы

```bash
git clone --recursive git@<ваш-сервер>:<группа>/iwp-private-example.git
cd iwp-private-example
cmake -S . -B build -DCMAKE_PREFIX_PATH=~/Qt/6.12.0/macos
cmake --build build -j8
./build/bin/Debug/iwp_host            # Windows: build\bin\Debug\iwp_host.exe
```

Если клонировали без `--recursive`: `git submodule update --init`. Без submodule CMake возьмёт
клон `InstrumentWorkbench`, лежащий рядом с этим репозиторием (если он есть); какой IWP взят,
видно в выводе CMake: `IWP sources: ...`.

В Qt Creator: *File → Open File or Project* → `iwp-private-example/CMakeLists.txt`, цель запуска
`iwp_host`. Это один проект: закрытый плагин, SDK и host отлаживаются вместе, точки останова
работают везде.

Проверка без железа: в приложении выберите **Hello instrument (example)**, в роли `scpi` транспорт
**Simulator**, подключитесь. На странице появятся `idn`, `voltage`, `temperature`.

## Что попадает в сборку

Только плагины из профиля. `products/example.cmake`:

```cmake
set(IWP_PLUGINS
    transport/tcp transport/serial transport/sim   # открытые: из iwp/plugins
    device/console                                 # открытый
    device/hello                                   # закрытый: из plugins/ этого репозитория
)
```

Имя ищется сначала в `iwp/plugins`, потом в `plugins/`. Если плагин с таким именем есть в обоих
местах, CMake остановится с ошибкой: закрытый плагин не может тихо подменить открытый.

Несколько спецсборок — несколько файлов в `products/`, выбор при конфигурации:

```bash
cmake -S . -B build-factory -DIWP_PRIVATE_PRODUCT=factory   # products/factory.cmake
```

## Новый закрытый плагин

1. Скопируйте `plugins/device/hello` в `plugins/device/<имя>`.
2. Переименуйте цель в `CMakeLists.txt` (`iwp_<имя>`), классы и файлы.
3. В `<имя>.json` задайте уникальный `id` (лучше с префиксом компании: `acme.plc`) и `name`.
   `apiVersion` должен совпадать с `IWP_API_VERSION` из `iwp/sdk/include/iwp/version.h`.
4. Добавьте `device/<имя>` в нужный профиль в `products/`.

Плагин пишется так же, как открытые: `iwp_add_plugin()`, интерфейсы `iwp/ifactories.h`,
`iwp::SessionBase`, `iwp::DeviceModel`. Образцы — открытые плагины в `iwp/plugins/`.

## Обновить IWP

```bash
cd iwp
git fetch && git checkout <тег или коммит>
cd ..
git add iwp && git commit -m "IWP -> <версия>"
```

После обновления пересоберите всё. Если в новой версии изменился `IWP_API_VERSION`, обновите
`apiVersion` в json своих плагинов (и, если нужно, код под изменённые интерфейсы).

## Изменить SDK вместе с плагином

Правки SDK и host — это открытый код, они делаются в `iwp/` и уходят обычным PR в
InstrumentWorkbench. Пока PR не принят, удобно собирать против своего рабочего клона IWP рядом:

```bash
cmake -S . -B build -DIWP_SOURCE_DIR=../InstrumentWorkbench
```

## Отдать плагин в виде бинарника

Если у получателя уже есть обычная сборка IWP той же версии, достаточно файла плагина
(`build/bin/Debug/plugins/libiwp_hello.dylib`, `.so`, `.dll`). Его кладут в папку `plugins/` рядом
с `iwp_host` или в любую папку из переменной окружения `IWP_PLUGIN_PATH`:

```bash
IWP_PLUGIN_PATH=/opt/acme/iwp-plugins ./iwp_host
```

Условия: тот же `IWP_API_VERSION` и та же версия Qt, тот же компилятор; на Windows ещё и тот же тип
сборки (Debug/Release). Иначе host не загрузит плагин и покажет причину в списке плагинов
(«API version mismatch» и т. п.). Плагин с тем же `id`, что уже загружен из другой папки,
пропускается.

## Первая настройка (один раз, при создании такого репозитория)

```bash
mkdir my-iwp-private && cd my-iwp-private && git init
git submodule add https://github.com/eXLuckiEr/InstrumentWorkbench.git iwp
# скопировать CMakeLists.txt, products/, plugins/, .gitignore из этого примера
git add . && git commit -m "Private IWP repository"
```

## Лицензии

IWP распространяется под MPL-2.0. Лицензия действует на уровне файлов: свои плагины в отдельных
файлах можно держать закрытыми. Если вы распространяете изменённые файлы самого IWP (SDK, host,
открытые плагины), эти изменения нужно опубликовать. Для коммерческих поставок уточните у юриста.
