1. git log сейчас выглядит так:

commit 0e214a3234895b39845695cb67e5550f8749b1e5 (HEAD -> main, origin/main, origin/HEAD)
Author: Lidarny <anisimovmaxim031@gmail.com>
Date:   Fri Dec 4 09:53:32 2026 +0700

    Delete programming/laba8/task

commit 82877ae4e77025066008e15ece013863fb95724c
Author: Lidarny <anisimovmaxim031@gmail.com>
Date:   Thu Dec 3 11:05:26 2026 +0700

    Update task8.py
...

2. После создания sort.c, git status выглядит так:

Текущая ветка: main
Эта ветка соответствует «origin/main».

Неотслеживаемые файлы:
  (используйте «git add <файл>...», чтобы добавить в то, что будет включено в коммит)
        sort.c

индекс пуст, но есть неотслеживаемые файлы
(используйте «git add», чтобы проиндексировать их)

3. После git add, git status выглядит так:

Текущая ветка: main
Эта ветка соответствует «origin/main».

Изменения, которые будут включены в коммит:
  (используйте «git restore --staged <файл>...», чтобы убрать из индекса)
        новый файл:    sort.c

4. После git commit, git status выглядит так:

Текущая ветка: main
Ваша ветка опережает «origin/main» на 1 коммит.
  (используйте «git push», чтобы опубликовать ваши локальные коммиты)

нечего коммитить, нет изменений в рабочем каталоге

5. После добавления комментария в sort.c, git status выглядит так:

Текущая ветка: main
Ваша ветка опережает «origin/main» на 1 коммит.
  (используйте «git push», чтобы опубликовать ваши локальные коммиты)

Изменения, которые не в индексе для коммита:
  (используйте «git add <файл>...», чтобы добавить файл в индекс)
  (используйте «git restore <файл>...», чтобы отменить изменения в рабочем каталоге)
        изменено:      sort.c

индекс пуст (используйте «git add» и/или «git commit -a»)

6. После git add, git status выглядит так:

Текущая ветка: main
Ваша ветка опережает «origin/main» на 1 коммит.
  (используйте «git push», чтобы опубликовать ваши локальные коммиты)

Изменения, которые будут включены в коммит:
  (используйте «git restore --staged <файл>...», чтобы убрать из индекса)
        изменено:      sort.c

7. После удаления старого и комментария и git commit, git status выглядит так:

Текущая ветка: main
Ваша ветка опережает «origin/main» на 2 коммита.
  (используйте «git push», чтобы опубликовать ваши локальные коммиты)

Изменения, которые не в индексе для коммита:
  (используйте «git add <файл>...», чтобы добавить файл в индекс)
  (используйте «git restore <файл>...», чтобы отменить изменения в рабочем каталоге)
        изменено:      sort.c

индекс пуст (используйте «git add» и/или «git commit -a»)

8. git log выглядит так:

commit ef6e9ee339dbd37ef50368095367080ea8c4e69d (HEAD -> main)
Author: Lidarny <anisimovmaxim031@gmail.com>
Date:   Fri Dec 4 10:26:11 2026 +0700

    Добавил новый комментарий и удалил старый

commit f5625137e5d7009f343f42bc446d519ed10ea2fe
Author: Lidarny <anisimovmaxim031@gmail.com>
Date:   Fri Dec 4 10:19:52 2026 +0700

    Создал файл sort.c
...


Ветки

1. Вывод git status в ветке main:

Текущая ветка: main
Эта ветка соответствует «origin/main».

нечего коммитить, нет изменений в рабочем каталоге

Вывод git status в ветке mybranch:

Текущая ветка: mybranch
нечего коммитить, нет изменений в рабочем каталоге

2. Вывод git log --oneline --graph в ветке mybranch:

* 91275ff (HEAD -> mybranch) Создал файл file1.txt и файл maxim
* 69775d7 Коммит последнего изменения
* ef6e9ee Добавил новый комментарий и удалил старый
* f562513 Создал файл sort.c
* 0e214a3 Delete programming/laba8/task
* 82877ae Update task8.py
...
  
Вывод git log --oneline --graph в ветке main:
*   13b696f (HEAD -> main, origin/main, origin/HEAD) Merge branch 'main' of https://github.com/Lidarny/study Смерджил коммиты
|\  
| * 6718fb2 Update README.md
* | 0c83fa3 Изменил цифру в 14 строке
|/  
* 69775d7 Коммит последнего изменения
* ef6e9ee Добавил новый комментарий и удалил старый
* f562513 Создал файл sort.c
...

3. После создания файла file2.txt в ветке main в ветке mybranch отсутствует этот файл:

(base) student@tsvs469e08-desktop:~/study/programming/lab9_git$ git switch mybranch 
Переключились на ветку «mybranch»
(base) student@tsvs469e08-desktop:~/study/programming/lab9_git$ ls
file1.txt  maxim  README.md  sort.c
