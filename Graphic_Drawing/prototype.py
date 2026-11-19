"""
Типы данных:
type Window = list[str]
type Coordinates = frozenset[tuple[int, int]]
type Graphic = tuple[Window, Coordinates]


Функции:
1) diverative(coords: frozenset[tuple[int, int]]) -> int
Считает производную функции в точке, используя кооринаты из списка координат

2) asking_window()
Спрашивает у пользователя необходимые для создания графика данные
- размер окна графика
- координаты угловых точек
- ...

3) create_graphic_window(
    screen_size: tuple[int, int],
    coords_1: tuple[int, int],
    coords_2: tuple[int, int],
) -> Graphic
Создаёт окно с размерами, заданными пользователем, и распределяет значения
координат по ячейкам

4) set_graphic(
    window: Window,
    coordinates: Coordinates,
    function = user_function()) -> Graphic
Устанавливает точки внутри окна, орентируясь на пользовательскую функцию, и
возвращает график.
Возвращаемый график - объект, хранящий в себе строки окна и координаты
только отмеченных на окне точек

5) graphic_format(
    graphic: Graphic,
    format_symbols: dict[str, str] = FORMAT_SYMBOLS,
) -> Window
Вычисляет производные в точках на графике и заменяет "*" на соответствующий
символ из шрифта Браиля, ориентируясь на значение производной.
"""