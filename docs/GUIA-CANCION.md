# Guía rápida: partes, canción, SIDES y SWITCH (YELL; desde la 1.2.0)

Las teclas se nombran como en la pantalla: F3 es la tecla de más a la izquierda (Fa) y G5 la última (Sol).
En la 1.1.0 no hay SIDES, y NAME, LOOP/SONG y SONG REC están una tecla más a la izquierda (C5, D5, E5).

## Partes

Una **parte** (A, B, C, D) es una foto completa de la música: los 6 instrumentos, sus notas y su automatización.
Cada proyecto tiene 4, y hay 8 proyectos. Con **SAVE** mantenido:

| Teclas | Qué hacen |
|---|---|
| F3 G3 A3 B3 | tocar A, B, C, D (en el compás siguiente; parado, al instante). Varias sin soltar SAVE: giran en ese orden |
| C4 D4 E4 F4 | guardar la música en A, B, C, D |
| G4 A4 B4 C5 | SIDE A, B, C, D: cambiar esa parte de lado |
| F#4 G#4 A#4 C#5 (negras) | SW A, B, C, D: la parte alterna sola entre sus dos lados (0.0.3) |
| D5 | NAME: cambiar el nombre (en USER o PROJECT) |
| E5 | LOOP / SONG: qué toca PLAY |
| F5 | SONG REC |
| G5 | ARRANGE |

## Los dos lados de una parte

- Al guardar sobre una parte, lo nuevo queda en el lado A y lo que había pasa a ser el lado B.
- SAVE + SIDE va de un lado al otro. Si la parte está sonando, el otro lado entra en el compás siguiente.
- Solo hay dos lados: guardar otra vez descarta el que no estabas usando.
- Guardar dos veces lo mismo no cambia nada.
- En SAVE > PROJECT (3/6), "A B" indica que la parte tiene lado B; el recuadro marca el que está puesto.

## Los dos lados de un instrumento

- **EDIT** mantenido + **A3** (SIDE) cambia la toma del instrumento elegido: sus notas, su largo, su división y su
  automatización. El sonido y la mezcla son los mismos en los dos.
- La primera vez el lado B está vacío: grabá ahí. Otra vez EDIT + A3, y vuelve el A.
- Las dos tomas se guardan con la parte.
- (1.4.1) La tecla dice adónde vas a ir: en el lado A dice SIDE: B, y en el B dice SIDE: A. En gris claro, esa toma
  está vacía; con el gris del resto del teclado, tiene notas.

## Alternar solo entre A y B (SWITCH, desde la 0.0.3)

- **Una parte:** SAVE mantenido + la tecla **negra** de esa parte (F#4 = A, G#4 = B, A#4 = C, C#5 = D; en la pantalla
  dicen SW A..SW D). Mientras la parte suena en LOOP, cambia de lado cada vuelta: una vuelta el lado A, la siguiente
  el B (o con otra proporción, ver abajo). Una vuelta dura lo que el patrón más largo de la parte (16 pasos de 1/16 = 1 compás; 64 pasos = 4 compases).
  El cambio entra justo en el compás, como SAVE + SIDE. Otra vez la misma tecla, se apaga y se queda en el lado donde
  esté. Solo se puede prender en una parte que tiene lado B (si no, la tecla está apagada y avisa NO SIDE B YET).
- **Un instrumento:** EDIT mantenido + **B3** (SWITCH A/B; la tecla al lado de SIDE). El instrumento elegido cambia de
  toma cada vez que termina su patrón: arranca la otra desde el paso 1, con su propio largo. La tecla se enciende
  mientras está prendido. Si la otra toma está vacía, avisa OTHER SIDE EMPTY: queda una vuelta sí y una vuelta no.
- **Proporciones (desde la 0.0.6; así desde la 0.0.9):** un toque de la tecla prende y otro toque apaga. Para elegir
  la proporción: **tocá la tecla y, sin soltar SAVE (o EDIT), girá cualquier perilla.** La tecla no hace falta
  sostenerla (en la 0.0.7 y la 0.0.8 sí, y con dos manos no se podía). A la derecha avanza, a la izquierda vuelve (y
  queda prendido). La pantalla dice cuál quedó (por ejemplo `T1: SWITCH 3A 1B`); al prenderlo te recuerda
  `TURN A KNOB: THE RATIO`. Al soltar SAVE o EDIT las perillas vuelven a lo de siempre. Al volver a prenderlo usa la
  última:

  | Perilla (desde 1A 1B) | Proporción | Suena |
  |---|---|---|
  | — | 1A 1B | A B A B … (como antes) |
  | 1 a la derecha | 2A 1B | A A B |
  | 2 | 3A 1B | A A A B: B una vez cada 3 A |
  | 3 | 4A 1B | A A A A B |
  | 4 | 7A 1B | siete A y una B (B cada 8 vueltas) |
  | 5 | 1A 2B | A B B |
  | 6 | 1A 3B | A B B B |
  | 7 | 2A 2B | A A B B |

  Si cambiás de lado a mano mientras está prendido, la cuenta sigue desde el lado donde quedó.
- Se pueden prender varios a la vez (partes e instrumentos).
- No funcionan mientras suena una canción (SONG) ni una cadena de partes.
- No se guardan: al apagar el FM-1 vuelven a estar apagados.
- Si guardás la parte mientras suena con SW prendido, el cambio no se puede hacer (STOP TO CHANGE SIDE) y SW se apaga.

## Armar la canción

La canción es una lista de hasta 16 filas: una parte y cuántos compases dura. Toca lo *guardado* en cada parte.

**Tocándola (SONG REC):** SAVE + F5, PLAY, y lanzá las partes con SAVE + F3..B3. Al dar STOP quedan escritas como
filas. Reemplaza la canción anterior.

**A mano (ARRANGE):** SAVE + G5.

| Control | Qué hace |
|---|---|
| Perilla 1 | la fila (al final, ADD y END) |
| Perilla 2 | la parte; a la izquierda de A, borrar la fila |
| Perilla 3 | los compases, 1 a 64 |
| Perilla 4 | la escena: a la derecha guarda los mutes, los macros y los efectos de ese momento; a la izquierda la borra |
| OCT+ | agregar una fila |
| Fila END, perilla 2 | STOP, x2 a x8 o LOOP |

**Escucharla:** en ARRANGE, PLAY toca la canción. Desde otra pantalla, SAVE + E5 elige LOOP (lo que estás editando) o
SONG. Mientras suena no se puede editar, y al terminar vuelve la música que tenías antes.


## Guardar sin miedo (cómo funciona y qué te protege)

- **Cada parte tiene dos lados.** Al guardar (SAVE + A4 B4 C5 D5… la tecla STORE de la parte), lo nuevo queda en el
  **side A** y lo que tenía antes pasa al **side B**. Si te equivocaste, SAVE + la tecla SIDE de esa parte lo trae de
  vuelta. Ojo: hay **solo dos**. Si guardás otra vez encima, lo de antes de antes se pierde.
- **Guardar lo mismo dos veces no borra nada:** si no cambiaste nada, no se escribe.
- **STORE pregunta antes de pisar** (desde la 0.0.8): si la parte ya tiene algo y **no es la que estás
  tocando**, aparece `STORE OVER B?` (abajo: `OLD ONE GOES TO SIDE B`). OCT+ guarda, OCT− cancela. Pasa sobre todo
  después de prender el equipo o de cambiar de proyecto con la perilla 1 de SAVE › PROJECT, porque ahí lo que suena
  sigue siendo lo de antes: era la forma más fácil de pisar una parte de otro proyecto sin darte cuenta. Sobre la parte
  en la que estás trabajando, o sobre una vacía, guarda enseguida como siempre.
- **Mientras suena, se guarda al parar.** Escribir el flash corta el sonido, así que con PLAY lo guardado queda en la
  memoria y se escribe cuando parás. La pantalla lo dice (`SAVED WHEN STOPPED`) y la tecla STORE titila hasta que se
  escribió. **Si apagás el equipo sin parar, eso se pierde.** Si guardás dos veces la misma parte antes de parar, solo
  queda la última (dice `UNSAVED ONE REPLACED`); el side B es lo que la parte tenía antes de que empezaras a tocar.
- **Cambiar de side mientras suena, aunque acabes de guardar** (desde la 0.0.9; antes decía `STOP TO CHANGE SIDE`):
  SAVE + la tecla SIDE pasa al side B en el próximo compás, y otra vez vuelve a lo que guardaste. Lo guardado espera
  en la memoria y al parar se escriben los dos, quedando elegido el lado en el que estabas. También funciona con el
  SWITCH A/B prendido.
- **Empezar algo nuevo:** en SAVE › PROJECT, elegí un proyecto y una parte vacía y hacé LOAD: `NEW EMPTY PART A?`.
  Quedan tus sonidos, sin notas, y lo que guardes va ahí (ver `GUIA-ARRANGEMENT-Y-CORTES.md`).
- **Antes de algo grande:** un backup desde el editor web guarda todos los proyectos en tu PC.
