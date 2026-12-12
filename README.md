### Описание

Планировщик для учебного семестра с консольным интерфейсом. Реализовано добавление, изменение, удаление пар, экзаменов, дедлайнов и личных задач в базу данных, можно поддерживать несколько баз данных. Также есть возможность вывода по различным фильтрациям: по диапазону приоритетов, по датам, по неделям и т. д.

### Сборка и запуск

Сборка из этой директории (нужен C++20):

```
g++ -std=c++20 *.cpp -o planner
```

Запуск:

```
./planner
```

### Архитектура

#### Иерархия событий

Базисный класс Event, от него наследуются Lesson, Exam, Deadline, PersonalTask. За счет полиморфизма для всех событий извне одинаково вызываются некоторые функции (например validate для валидации введенных данных), можно хранить коллекции, использующие Event, и совершать операции как над частными случаями

#### Коллекция событий

В классе Registry реализовано взаимодействие с коллекцией событий: операции добавления, удаления, доступа по индексу и т. д. В дальнейшем все взаимодействия с коллекциями ведутся через Registry (в том числе при взаимодействии с базой данных)

#### База данных

Для взаимодействия с базой данных реализованы 3 класса: DatabaseParser, DatabaseConnection, DatabaseGuard.

В DatabaseParser реализованы парсеры для различных типов значений (даты, числа, строки, bool), и методы для преобразования строки в объект события и наоборот.

DatabaseConnection - класс-синглтон для взаимодействия с базой данных. Мы сделали синглтон, потому что подразумевается, что одновременно не может быть несколько объектов для взаимодействия с базой, чтобы не возникало коллизий (например, если оба объекта изменяют тот же файл). В классе реализованы методы для создания новой базы, подключения к уже имеющейся, отключения от базы и взаимодейтсвия с объектами внутри базы. До того как изменения применены (с помощью метода save), изменения не записываются в файл. После подключения загружаются данные с помощью парсера и передаются в Registry внутри Planner (главный класс для взаимодествия с программой).

DatabaseGuard - обертка над DatabaseConnection, для соответствия идиоме RAII. Следит за тем, чтобы подключение всегда корректно закрывалось

Также в основном цикле при возникновении каких-либо ошибок при работе с базой, прежде всего предлагается сохранить изменения, а потом уже закрыть подключение. Между запусками базы сохраняются, к ним можно повторно подключаться и создавать новые. **Базы данных должны иметь расширение .db**

#### Консольное взаимодействие

Взаимодействие с консолью вынесено в отдельный класс ConsoleUI. Также есть классы Command - хранит необходимую информацию для последующего вызова команды из Planner; ConsoleInput - отвечает за парсинг строк и преобразования их в Command. Далее после парсинга в ConsoleUI приходят объекты Command, и там уже идет вывод нужной информации в консоль (например подсказки по вводу, информация об ошибках и т. д.) и вызов Planner для команд

#### Planner

Planner - основной объект для запуска всех команд. Через него проходят все взаимодействия, он вызывает все функции

#### Исключения

Сделана иерархия исключений. Базисный PlannerError, от него наследуются все ошибки. За счет этого можно в try catch ловить отдельные сценарии ошибок и на их основе предпринимать нужные действия (например, при возникновении StorageError вызывается функция, которая по желанию может сохранить изменения, чтобы не потерять прогресс при закрытии подключения)

### Выполненные требования C++

* **RAII** - при взаимодействии с базой данных сделан DatabaseGuard, используются unique_ptr
* **Rule of five/zero** - сделано для Registry, DatabaseGuard
* **Полиморфизм** - используется в иерархиях событий и ошибок
* **Безопасность и ошибки** - ошибки обрабатываются через try catch, подключение к базе данных устойчиво к ошибкам за счет DatabaseGuard и синглтона
* **Function templates** - применяются для функций filter_events, sort_events
* **Class template** - используется EventUpdate для функции update, где требуются похожие действия для разных типов изменяемых полей
* **Rvalue references** - через std::move передается владение объектами без копирования, в Registry реализован перемещающий конструктор и перемещающий оператор присваивания, они передают коллекцию без копирования
* **Lambdas** - применяются лямбды в алгоритмах для взаимодействия с коллекцией
* **Smart pointers** - используется unique_ptr для работы с событиями
* **SOLID** - проект выполнен в согласии с принципами SOLID, имеет модульную архитектуру

### Поддерживаемые функции и сигнатура

* `create filename.db` - создать новую базу и подключиться к ней
* `connect filename.db` - подключиться к существующей базе
* `add id DD.MM hh:mm priority lesson subject teacher duration` - добавить пару: предмет, преподаватель и длительность
* `add id DD.MM hh:mm priority deadline subject done` - добавить дедлайн: предмет, done (0 - не выполнен, 1 - выполнен)
* `add id DD.MM hh:mm priority exam subject place` - добавить экзамен: предмет, место
* `add id DD.MM hh:mm priority personal_task name done` - добавить личную задачу: название, done (0 - не выполнена, 1 - выполнена)
* `add id DD.MM.YYYY hh:mm priority type other_args` - актуальный формат добавления события с годом; дополнительные аргументы зависят от типа события
* `update id field new_value` - изменить поле события: teacher, subject, place, name, priority, duration, day, month, hour, minute или done; поле должно быть доступно у выбранного типа события
* `remove id` - удалить событие по id
* `list` - получить все события в хронологическом порядке
* `list_priorities` - получить события с приоритетом от 8, по убыванию приоритета
* `list_date DD.MM.YYYY` - получить события за указанную дату в хронологическом порядке
* `list_week YYYY N` - получить события за неделю N указанного года по ISO, с понедельника по воскресенье
* `list_type type` - получить события выбранного типа: lesson, deadline, exam или personal_task
* `list_priorities min max` - получить события с приоритетом от min до max включительно, по убыванию приоритета (по умолчанию диапазон от 8 до 10)
* `update id year new_value` - изменить год события
* `save` - записать текущую коллекцию в файл подключенной базы
* `disconnect` - закрыть подключение
* `help` - вывести список команд
* `quit` - завершить программу

### Ограничения входных данных

* `id` - положительное уникальное число
* `priority` - число от 0 до 10
* `DD.MM.YYYY hh:mm` - корректная дата и время
* Строковые аргументы и имена файлов допускают латинские буквы, "_" и ".", без пробелов

### Пример работы программы

Перед запуском файлов first_database.db и second_database.db в текущей директории не должно быть

#### Ввод:

```
help
create first_database.db
add 1 15.12.2026 09:30 5 lesson Math Ivan 90
add 2 16.12.2026 23:59 9 deadline Physics 0
add 3 20.12.2026 10:00 10 exam Math Room
add 4 15.12.2026 18:00 3 personal_task Read_book 0
update 1 teacher Petr
update 1 priority 8
update 1 duration 120
update 2 done 1
list
list_date 15.12.2026
list_date 01.01.2027
list_week 2026 51
list_type lesson
list_type deadline
list_type exam
list_type personal_task
list_priorities
list_priorities 3 8
save
disconnect
create second_database.db
add 1 14.12.2026 12:00 7 lesson Physics Olga 60
add 2 15.12.2026 18:00 3 personal_task Buy_books 0
add 3 18.12.2026 23:59 9 deadline Physics 0
update 1 subject Mechanics
update 1 day 16
update 1 month 12
update 1 year 2026
update 1 hour 14
update 1 minute 15
update 2 name Read_notes
update 2 done 1
remove 3
list
list_date 16.12.2026
list_week 2026 51
list_type personal_task
list_priorities
list_priorities 0 7
disconnect
y
connect first_database.db
update 3 place Hall
remove 4
save
disconnect
connect first_database.db
update 1 teacher Temporary
disconnect
n
connect second_database.db
update 1 priority 10
update 2 done 0
quit
y
```

#### Вывод

```
create filename.db - create database and connect
connect filename.db - connect to database
save - save changes
disconnect - disconnect from database
add id DD.MM.YYYY hh:mm priority type other_args - add event
  lesson: subject teacher duration
  deadline: subject done
  exam: subject place
  personal_task: name done
  done: 0 or 1; priority: from 0 to 10
remove id - delete event by id
list - show all events in chronological order
list_date DD.MM.YYYY - show events for one day
list_week YYYY N - show ISO week N, Monday to Sunday
list_type type - lesson, deadline, exam or personal_task
list_priorities [min max] - highest first, default 8 to 10
update id field new_value - update event field
  string: teacher, subject, place, name
  int: priority, duration, day, month, year, hour, minute
  bool: done (0 or 1)
help - print list of commands
quit - exit program
create filename.db - create database and connect
connect filename.db - connect to database
save - save changes
disconnect - disconnect from database
add id DD.MM.YYYY hh:mm priority type other_args - add event
  lesson: subject teacher duration
  deadline: subject done
  exam: subject place
  personal_task: name done
  done: 0 or 1; priority: from 0 to 10
remove id - delete event by id
list - show all events in chronological order
list_date DD.MM.YYYY - show events for one day
list_week YYYY N - show ISO week N, Monday to Sunday
list_type type - lesson, deadline, exam or personal_task
list_priorities [min max] - highest first, default 8 to 10
update id field new_value - update event field
  string: teacher, subject, place, name
  int: priority, duration, day, month, year, hour, minute
  bool: done (0 or 1)
help - print list of commands
quit - exit program
1 15.12.2026 09:30 8 lesson Math Petr 120
4 15.12.2026 18:00 3 personal_task Read_book 0
2 16.12.2026 23:59 9 deadline Physics 1
3 20.12.2026 10:00 10 exam Math Room
1 15.12.2026 09:30 8 lesson Math Petr 120
4 15.12.2026 18:00 3 personal_task Read_book 0
no events
1 15.12.2026 09:30 8 lesson Math Petr 120
4 15.12.2026 18:00 3 personal_task Read_book 0
2 16.12.2026 23:59 9 deadline Physics 1
3 20.12.2026 10:00 10 exam Math Room
1 15.12.2026 09:30 8 lesson Math Petr 120
2 16.12.2026 23:59 9 deadline Physics 1
3 20.12.2026 10:00 10 exam Math Room
4 15.12.2026 18:00 3 personal_task Read_book 0
3 20.12.2026 10:00 10 exam Math Room
2 16.12.2026 23:59 9 deadline Physics 1
1 15.12.2026 09:30 8 lesson Math Petr 120
1 15.12.2026 09:30 8 lesson Math Petr 120
4 15.12.2026 18:00 3 personal_task Read_book 0
database disconnected
2 15.12.2026 18:00 3 personal_task Read_notes 1
1 16.12.2026 14:15 7 lesson Mechanics Olga 60
1 16.12.2026 14:15 7 lesson Mechanics Olga 60
2 15.12.2026 18:00 3 personal_task Read_notes 1
1 16.12.2026 14:15 7 lesson Mechanics Olga 60
2 15.12.2026 18:00 3 personal_task Read_notes 1
no events
1 16.12.2026 14:15 7 lesson Mechanics Olga 60
2 15.12.2026 18:00 3 personal_task Read_notes 1
save changes before disconnect? (y/n): saved changes
database disconnected
database disconnected
save changes before disconnect? (y/n): database disconnected
save changes before disconnect? (y/n): saved changes
database disconnected
```

#### Содержимое first_database.db

Сохранены 3 события. Задача с id=4 удалена. Изменение преподавателя на
"Temporary" отменено ответом "n", поэтому в файле осталось значение "Petr"

```text
1 15.12.2026 09:30 8 lesson Math Petr 120
2 16.12.2026 23:59 9 deadline Physics 1
3 20.12.2026 10:00 10 exam Math Hall
```

#### Содержимое second_database.db

Дедлайн с id=3 удалили. Последние изменения приоритета и статуса задачи сохранены
ответом "y" при выходе из программы.

```text
1 16.12.2026 14:15 10 lesson Mechanics Olga 60
2 15.12.2026 18:00 3 personal_task Read_notes 0
```
