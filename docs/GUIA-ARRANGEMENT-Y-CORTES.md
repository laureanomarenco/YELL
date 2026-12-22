# Guía: armar la canción (ARRANGE) y hacer cortes en la batería (YELL 0.0.5)

Las teclas se nombran como en la pantalla: F3 es la de más a la izquierda (Fa) y G5 la última (Sol). Las **negras**
se cuentan 1, 2, 3… desde la izquierda: 1 = F#3, 2 = G#3, 3 = A#3, 4 = C#4, 5 = D#4, 6 = F#4, 7 = G#4, 8 = A#4,
9 = C#5, 10 = D#5.

"Mantené X + Y" quiere decir: apretá X, sin soltarla apretá Y.

Esta guía sale del código y del manual del firmware, no de probarlo en el equipo. Si algo no hace lo que dice acá,
avisame.

---

## 1. El modo ARRANGE (la canción)

### Qué es

Una **canción** es una lista de hasta **16 filas**. Cada fila dice: *esta parte, tantos compases*. Por ejemplo:

| Fila | Parte | Compases | Qué es en la canción |
|---|---|---|---|
| 1 | A | 4 | intro |
| 2 | B | 8 | estrofa |
| 3 | C | 8 | estribillo |
| 4 | B | 8 | estrofa |
| 5 | C | 8 | estribillo |
| END | STOP | | se para |

La canción toca lo **guardado** en cada parte. Primero armá las partes:

1. Hacé la música (los 6 instrumentos).
2. Guardala en una parte con **SAVE + C4 / D4 / E4 / F4** (A, B, C, D).
3. Repetí para cada parte. Para probarlas mientras suenan: **SAVE + F3 / G3 / A3 / B3** (entran en el compás
   siguiente).

Las otras teclas con SAVE mantenido (SIDE, SW, NAME…) están en `GUIA-CANCION.md`.

### Forma 1: tocándola (SONG REC)

1. **SAVE + F5** (SONG REC).
2. **PLAY**.
3. Lanzá las partes en el orden que quieras con **SAVE + F3..B3**, cuando quieras que cambien.
4. **STOP**: lo que tocaste queda escrito como filas (cada parte con los compases que sonó).

Reemplaza la canción que había. Es lo más rápido; después la corregís a mano en ARRANGE.

### Forma 2: a mano (ARRANGE)

**SAVE + G5** abre ARRANGE.

| Control | Qué hace |
|---|---|
| Perilla 1 | elige la fila (al final están ADD y END) |
| Perilla 2 | la parte de esa fila (A, B, C, D); más a la izquierda de A, **borra la fila** |
| Perilla 3 | cuántos compases dura, de 1 a 64 |
| Perilla 4 | la **escena**: a la derecha la guarda en esa fila, a la izquierda la borra (ver abajo) |
| OCT+ | agrega una fila |
| Fila END, perilla 2 | qué pasa al terminar: STOP, repetir x2 a x8, o LOOP (vuelve a empezar siempre) |

### Escucharla

- En ARRANGE, **PLAY** toca la canción desde la primera fila.
- Desde cualquier otra pantalla, **SAVE + E5** elige qué toca PLAY: **LOOP** (la parte que estás editando) o
  **SONG** (la canción).
- Mientras suena la canción **no se puede editar** (avisa STOP TO EDIT). Al terminar vuelve la música que tenías.
- Mientras suena la canción, el SWITCH A/B (alternar lados solo) no corre.

### Las escenas (lo que sirve para los cortes)

Una **escena** es una foto de los mutes y otros ajustes en vivo, guardada en una fila. Se guarda:

- qué pistas están muteadas;
- qué grupos de la batería están muteados (KICK, SNARE, HAT, PERC);
- las macros;
- los efectos punch-in.

Para guardarla:

1. Prepará los mutes como los querés (ver sección 2).
2. En ARRANGE, elegí la fila con la perilla 1.
3. Girá la **perilla 4 a la derecha**.

**Ojo: la escena rige hasta la próxima fila que tenga escena.** Si en una fila muteaste el bombo para un corte, la
fila siguiente necesita su propia escena con todo prendido. Si no, el bombo sigue muteado el resto de la canción.

### Receta: un corte de un compás antes del estribillo

La idea es que la batería se calle (o quede solo el hat) un compás y vuelva entera en el estribillo:

| Fila | Parte | Compases | Escena |
|---|---|---|---|
| 1 | B | 7 | todo prendido |
| 2 | B | 1 | **bombo y caja muteados** (GLO + negras 7 y 8, ver 2.1) |
| 3 | C | 8 | **todo prendido otra vez** (GLO + E4 desmutea todo, después perilla 4) |

Es la misma parte B partida en 7 + 1 compases: el último compás suena con el corte.

---

## 2. Cortes en la batería, en vivo

Nada de esto cambia las notas guardadas: al soltar, o al volver a apretar, todo vuelve a como estaba.

### 2.1 Callar sonidos del kit (quedan apagados hasta que los volvés a prender)

| Teclas | Qué calla |
|---|---|
| **EDIT + negras 1–8** | un sonido del kit: 1 bombo, 2 caja, 3 aplauso, 4 hat cerrado, 5 hat abierto, 6 tom, 7 rim, 8 BELL / plato |
| **GLO + negras 7–10** | un grupo: 7 KICK, 8 SNARE, 9 HAT, 10 PERC |
| **GLO + negras 1–6** | una pista entera (T1..T6) |
| **GLO + E4** | prende todo lo muteado |

Cada toque prende o apaga. Una escena de ARRANGE guarda los mutes de **pistas** y de **grupos** (GLO). Para los cortes
dentro de la canción usá esos; los sonidos sueltos (EDIT + negras) no figuran entre lo que guarda la escena.

### 2.2 Cortes de golpe, mientras mantenés (vuelven al soltar)

| Teclas | Qué hace |
|---|---|
| **FX + negras 1–6** | calla esa pista mientras la mantenés: el corte clásico, soltás y entra en el tiempo |
| **GLO + F3..D4** | deja **sola** esa pista (T1..T6) mientras la mantenés: todo lo demás se corta |

### 2.3 Redobles, cortes con efecto y paradas (FX mantenido)

Mantené **FX** y una tecla. El efecto entra en la próxima semicorchea y se va al soltar.

| Tecla | Efecto | Para qué |
|---|---|---|
| F3 / G3 / A3 | REPEAT 1/8, 1/16, 1/32 (repite el último pedacito) | redoble que se cierra: 1/8 → 1/16 → 1/32 |
| C4 | TAPE STOP (la cinta se frena) | parada final o corte antes de una parte |
| F4 | 1/2 TEMPO | la batería a mitad de velocidad |
| G4 | DEC− | golpes cortos y secos |
| B4 / C5 | STUTTER 1/8, 1/16 (repite el último golpe) | redoble sobre un golpe |
| E5 | ARP; en una batería, un **fill** distinto cada vez que apretás | fills al final de la frase |
| B3 | GLITCH | cortes y saltos tipo CD rayado |

- **A#4 con FX mantenido** elige a qué pistas van los efectos de nota (de D4 a F5: 1/2 TEMPO, DEC−, STUTTER, ARP):
  ALL, SYN o **DRM**. Con **DRM** tocan solo la batería y el resto sigue normal.
- **REPEAT, TAPE STOP y GLITCH van sobre todo lo que suena**, no solo la batería.

### 2.4 LIVE › MANO: loops cada vez más cortos

**GLO**, y SELECT hacia la izquierda de MIXER (o tocá GLO varias veces) hasta **LIVE › MANO**. En esta página el
teclado no toca notas: es un tablero.

1. Mantené la **negra de la pista de batería** (1 = T1…). Sin ninguna negra, actúa sobre todas.
2. Mantené una blanca:

| Tecla | Qué hace |
|---|---|
| C4 / D4 / E4 / F4 | LOOP de 8, 4, 2, 1 pasos desde donde está sonando: 8 → 4 → 2 → 1 es el redoble que se acelera de la electrónica |
| B4 / C5 | RATCH x2, x3 (cada paso dos o tres veces) |
| D5 | THIN (calla la mitad de los golpes) |
| G4 | REV (al revés) |
| F3 / G3 | a mitad / al doble de velocidad |

3. Soltá: la pista vuelve **en fase**, donde estaría si no la hubieras tocado.

- **G#4 LATCH**: las blancas quedan prendidas sin mantenerlas (otro toque las apaga).
- **OCT− tocado**: todo vuelve, en el pulso siguiente.
- **OCT+ dos veces**: escribe el cambio en la secuencia. Se deshace con GLO + G4.

En **LIVE › RIELES** está lo mismo con perillas. La perilla 3 (**CORTE**) deja sonar solo los primeros N pasos.

---

## 3. Cortes que quedan escritos en la parte

### 3.1 Una segunda toma de la batería (SIDE B del instrumento)

Grabá la variación con el corte en la otra toma de la pista de batería:

1. Elegí la pista de batería.
2. **EDIT + A3** (SIDE) y grabá ahí el patrón con el corte o el fill.
3. **EDIT + A3** otra vez para volver a la toma normal. Usalo para cambiar entre las dos cuando quieras.
4. **EDIT + B3** (SWITCH A/B): alterna solo, una vuelta la normal y una vuelta la del corte.

Detalles en `GUIA-CANCION.md`.

### 3.2 Un fill que suena solo cuando apretás FX (paso con FILL)

En **SEQ › COMP** se le pueden dar reglas a cada paso (el paso donde está el cursor de SEQ › STEP, perilla 1):

- **FILL**: el paso suena **solo mientras mantenés FX**. Escribí un redoble en el último compás con FILL: no suena
  nunca, salvo cuando apretás FX.
- **KILL**: en ese paso se corta todo lo que la pista venía sonando (un corte seco).
- **Perilla 4, EVERY**: en qué vueltas del patrón actúa el paso. Por ejemplo **4:4** = solo en la cuarta vuelta: un
  fill automático cada 4 vueltas. **1:2** y **2:2** alternan.

### 3.3 Herramientas rápidas sobre un carril (SEQ mantenido)

En una pista de batería, con **SEQ** mantenido:

1. Elegí el sonido con las **negras 1–8** (el carril).
2. Tocá una blanca:

| Tecla | Qué hace sobre ese carril |
|---|---|
| G4 | CLR: lo borra |
| A4 | REV: lo da vuelta |
| B4 | FILL: le escribe un fill |
| C5 | RND: lo hace al azar |

**No tienen deshacer:** guardá la parte antes.

### 3.4 Grabar los efectos de FX en la parte (carril PUNCH)

Con **REC armado y sonando** (no en una canción), mantené FX y los efectos (de D4 a F5, GLITCH, TAPE STOP…). Quedan
grabados en el carril de la parte (FX › PUNCH, 4 compases). Así el redoble o el TAPE STOP vuelven cada vez que suena
la parte, también dentro de la canción.

- **FX + G5** borra donde pasa el cabezal.
- Parado, **FX + G5** borra todo el carril.

---

## Resumen: qué usar para cada cosa

| Quiero… | Usá |
|---|---|
| que la batería se calle un compás en la canción | ARRANGE: fila de 1 compás con escena (y la fila siguiente con su escena) |
| un corte en vivo, que vuelve al soltar | FX + negra de la pista |
| sacar el bombo o la caja un rato | EDIT + negra del sonido, o GLO + negra del grupo |
| un redoble que se acelera | LIVE › MANO: LOOP 8 → 4 → 2 → 1, o FX + REPEAT 1/8 → 1/16 → 1/32 |
| un fill distinto cada vez | FX + E5 (con A#4 en DRM) |
| una parada final | FX + C4 (TAPE STOP), o END en STOP |
| un fill cada 4 vueltas, sin tocar nada | pasos con EVERY 4:4 (SEQ › COMP) |
| un fill solo cuando lo pido | pasos con FILL (suenan con FX mantenido) |
| una versión de la batería con el corte | SIDE B de la pista (EDIT + A3), o SWITCH (EDIT + B3) |

YELL es una versión de JIANT FM (Juan Jiant), basada en Felucca (Leo Kuroshita). GPL-3.0-only. No afiliado a M-VAVE.
