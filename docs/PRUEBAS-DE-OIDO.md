# Pruebas de oído de los kits de YELL

Un backup para el FM-1 con **una canción (LIBRARY) por cada kit de YELL**. Cada canción tiene 4 partes, A, B, C y D, y en las cuatro canciones cada parte prueba lo mismo, así se pueden comparar los kits entre sí.

Archivo: `YELL-pruebas-kits.json`. Además, en `wav/` está cada parte tocada en la PC con el código del firmware: sirve para escuchar antes de cargarlo, aunque **lo que vale es cómo suena en el equipo**.

Ningún sonido de este backup fue escuchado por quien lo armó: son propuestas para que las juzgues de oído.

## Antes de empezar (importante)

Restaurar un backup **reemplaza todo** lo que tiene el FM-1: las 8 canciones, los ajustes y los presets de usuario.

1. Conectá el FM-1 al editor web y, en **Complete backup**, tocá **Save backup**. Guardá ese archivo: es tu música de ahora.
2. Tocá **Restore backup** y elegí `YELL-pruebas-kits.json`.
3. Cuando termines las pruebas, volvé a restaurar **tu** backup del paso 1.

Los ajustes y los presets de usuario de este archivo salen de tu backup del 18/12/2026. Si guardaste presets nuevos después, en el paso 3 vuelven.

## Qué hay en cada canción

| Canción | Kit | Tempo | T2 bajo | T3 lead | T4 acordes | T5 arpegio | T6 color |
|---|---|---|---|---|---|---|---|
| 1 | SYNTH POP | 118 | POP BASS | POP LEAD | POP STAB | ARP PLUCK | GLASS PAD (PHASE) |
| 2 | ELECTROPUNK | 132 | PUNK BASS | PUNK LEAD | PUNK STAB | GB ARP (LOFI) | PUNK GTR |
| 3 | POST PUNK | 126 | HOOK BASS | POST GTR | FACTORY PAD | PLUCK | DARK GLASS (PHASE) |
| 4 | EBM FACTORY | 120 | EBM BASS | IND SIREN | DIGI STAB (PHASE) | RESO (PHASE) | IND CLANG (NOISE) |

- **T1** es siempre la batería (DRUM-X con el kit de la canción).
- Todo es ANALOG salvo lo que dice otro motor entre paréntesis.
- **POST PUNK** sigue tus partes de referencia del backup (HOOK BASS, POST GTR, FACTORY PAD con acordes, PLUCK con arpegio, DARK GLASS). Los otros tres los elegí por género entre los presets de YELL.
- Todas las partes están en **La menor** (SCL: ROOT A, MIN), 4 compases de 1/16 (LEN 64), con la vuelta **Am – F – C – G** (EBM: Am – Am – F – G).
- Cada pista arranca con el **LEVEL inicial de su preset**: es la mezcla de partida que propone YELL, sin retoques.

## Qué prueba cada parte

Las partes se llaman, por ejemplo, `PPUNK A BASE`, `PPUNK B FULL`, `PPUNK C KIT` y `PPUNK D BASS`.

| Parte | Batería | Bajo | Instrumentos |
|---|---|---|---|
| **A BASE** | solo **bombo y caja** | **sin arpegiador** (línea propia del género) | T4 **con CHORD** (acorde de 3 notas) · T5 con **ARP** |
| **B FULL** | el **kit entero** en un ritmo del género (los 8 sonidos) | **con arpegiador** (octavas) | T3 lead · T4 el mismo de A pero **sin CHORD** (nota sola) · T5 ARP · T6 |
| **C KIT** | **cada sonido solo**, medio compás cada uno, en orden: KICK, SNARE, CLAP, HATCL, HATOP, TOM, RIM, BELL. El 4.º golpe de cada uno va acentuado | – | – |
| **D BASS** | – | **el bajo solo**: compases 1-2 **sin ARP** (T2), compases 3-4 **el mismo sonido con ARP** (T3) | – |

- **A contra B, en T4:** el mismo sonido y el mismo ritmo, con acorde y sin acorde.
- **D:** el mismo bajo con y sin arpegiador, sin nada más sonando.
- **En modo SONG**, cada canción toca A → B → C → D, 4 compases cada una, y vuelve a empezar.

### Ritmos (simples, a propósito)

- **SYNTH POP:** bombo en negras, caja en 2 y 4 con aplauso en el 4, hats en corcheas con uno abierto al final del compás, rim de a ratos, redoble de tom al cierre, BELL (el plato de aire) al principio.
- **ELECTROPUNK:** bombo en negras y uno más, caja con aplauso, hats en semicorcheas con abiertos a contratiempo, toms al cierre.
- **POST PUNK:** toms graves a contratiempo, bombo espaciado, rim, hats en corcheas con un abierto cada 2 compases (el caso de TU MAL).
- **EBM:** bombo en negras, hats a contratiempo, ticks de rim, el IND CLANG (T6) como metal en los contratiempos.

## Cómo están hechos el ARP y el CHORD (para que no sorprenda)

En YELL, el **ARP** (página ARP) y el **CHORD** (SCL > CHORD) transforman lo que tocás **con las teclas**. El secuenciador no los aplica a los pasos guardados: al grabar, escriben en los pasos lo que tocaron. Por eso tus partes de referencia tienen el arpegio nota por nota.

Estas partes están hechas igual que si las hubieras grabado:

- **CHORD:** el acorde de 3 notas está escrito en el paso. Lo calcula la misma función del firmware, así que es el que daría CHORD TRIAD en La menor.
- **ARP:** las notas del arpegio (UP, 1/16, 2 octavas; el bajo de POST PUNK en 1/8) están escritas una por una.
- Esas pistas quedan además con **ARP** y **CHORD** encendidos. Si tocás teclas sobre T4 (en A) o T5, suena igual que lo grabado. Para escuchar el bajo con el arpegiador tocando en vivo, usá T3 de la parte D.

## Qué escuchar

- **Kit, parte C:** que cada tecla suene como dice: caja y aplauso de ELECTROPUNK y EBM, el bombo de EBM, los hats nuevos de POST PUNK y el plato de aire en los 4 kits.
- **Kit, parte B:** que nada tape a la caja ni al bombo cuando suena todo, y los hats contra las guitarras (POST GTR, PUNK GTR).
- **Bajo, partes A y D:** que se escuche bien en el parlante del FM-1 y en auriculares, y si el arpegio de octavas queda bien.
- **Acordes, T4:** si el acorde (parte A) satura o se emborrona comparado con la nota sola (parte B).
- **Mezcla:** si algún LEVEL inicial queda muy fuerte o muy débil (cada preset trae el suyo).

Anotá lo que no te guste por parte y pista (por ejemplo, "EPUNK C: CLAP muy fino"). Con eso se corrigen los kits o los presets.

## Proyecto vacío

`YELL-proyecto-vacio.json` deja el FM-1 limpio, para empezar de cero:

- Las **8 canciones quedan vacías**.
- La música actual queda como después de **NEW PROJECT**: los sonidos de arranque de YELL (T1 DRUM-X POST PUNK, T2 HOOK BASS, T3 PUNK LEAD, T4 FACTORY PAD, T5 DARK GLASS, T6 IND CLANG), sin notas y sin nombre, a 120.
- Los ajustes y los presets de usuario salen de tu backup del 18/12, igual que en el de pruebas.

Se carga igual: primero **Save backup** de lo que tengas y después **Restore backup** con este archivo. También borra todo lo demás.

## Presets de ambient y vientos (desde la 0.0.4)

Otro backup, `YELL-pruebas-presets.json`, con **dos canciones** para los presets nuevos (las otras 6 vacías). Se usa igual: primero guardá tu backup, después restaurá este, y al terminar volvé al tuyo. Los WAV de la PC están en `wav-presets/`.

| Canción | Kit | Tempo | Partes |
|---|---|---|---|
| 1 GORE (ambient, downtempo; Bohren & der Club of Gore) | ACOUSTIC | 66 | A NOCHE, B DOWN, C KEYS, D DRONE |
| 2 WIND (vientos: trompetas de Death in June, cuernos marciales) | INDUSTRIAL | 92 | A MARCH, B CALLS, C SOLO, D LENTO |
| 3 SHOUT (voces gritadas para punk y EBM, el kit INDUSTRIAL arreglado) | ELECTROPUNK, EBM FACTORY, INDUSTRIAL | 132 | A PUNK, B EBM, C VOCES, D INDUST |

| Parte | Qué suena |
|---|---|
| GORE A NOCHE | batería a medio tiempo, DOOM BASS, **GORE SAX** (melodía lenta), **GORE RHODES** (acordes), **NOIR VIBES** (arpegio), **MELLO STR** |
| GORE B DOWN | un break lento, DOOM BASS, **FLUGEL** (melodía), **DOWN KEYS** (acordes cortados), **AMB DRONE** |
| GORE C KEYS | sin batería, un compás cada uno: GORE RHODES, NOIR VIBES, DOWN KEYS, MELLO STR |
| GORE D DRONE | solo AMB DRONE y DOOM BASS |
| WIND A MARCH | marcha (bombo en 1 y 3, redobles, toms), DOOM BASS, **WAR TRUMPET** (fanfarria), **LOW HORNS** (acordes), **WAR HORN** (notas largas) |
| WIND B CALLS | **BUGLE** (llamadas), GORE SAX, LOW HORNS |
| WIND C SOLO | sin batería, un compás cada uno: WAR TRUMPET, WAR HORN, BUGLE, LOW HORNS |
| WIND D LENTO | sin batería: GORE SAX (compases 1-2), FLUGEL (3-4), sobre MELLO STR |
| SHOUT A PUNK | ELECTROPUNK, PUNK BASS, PUNK GTR; **PUNK SCREAM** (compases 1 y 3) y **GANG SCREAM** (2 y 4) |
| SHOUT B EBM | EBM FACTORY, EBM BASS; **LOW SCREAM** y un **SCREAM** largo en el compás 4 |
| SHOUT C VOCES | sin batería, un compás cada uno: PUNK SCREAM, GANG SCREAM, **GRITO**, LOW SCREAM |
| SHOUT D INDUST | el kit **INDUSTRIAL** solo, medio compás cada sonido (como la parte C de los kits): bombo, caja, aplauso, hats, tom, rim, plato |

Qué escuchar:
- El **vibrato** de los vientos (entra tarde, como un músico): si es mucho o poco, si va rápido o lento.
- El **ataque**: el saxo, el fliscorno y los cornos entran suaves (unos 40 ms); la trompeta y el clarín, más rápido.
- **WAR HORN** sale del BRASS de fábrica de FM6, que entra creciendo y no queda parejo: en WIND C se escucha más bajo que la trompeta.
- El **trémolo** del Rhodes (lento) y del vibráfono (el del motor, ~5 Hz).
- Si **dos pistas FM6** sonando juntas (Rhodes y vibráfono en GORE A) pierden notas con el procesador exigido.
- Las **voces gritadas** (desde la 0.0.7 todas del tipo de SCREAM, sin palabras): si las otras cuatro te gustan como SCREAM, si la distorsión es mucha o poca, y si GANG SCREAM suena a coro.
- La **caja y el aplauso del INDUSTRIAL**: si ya no son un siseo, y si el bombo quedó con golpe.

## Rehacerlo (para quien mantenga el repo)

Presets (0.0.4): `python3 tools/kit_test_backup.py --presets <tu-backup.json> <carpeta>` (las canciones en `tests/kit_test_backup.c` `build_p`).


```sh
python3 tools/kit_test_backup.py <tu-backup.json> <carpeta-de-salida>
python3 tools/kit_test_backup.py --vacio <tu-backup.json> <carpeta-de-salida>   # el proyecto vacío
```

- Toma los ajustes y los presets de usuario del backup que le des. Conviene uno recién hecho.
- Arma las 16 partes con el código del firmware (`tests/kit_test_backup.c`).
- Las restaura en un flash simulado con el mismo camino que el editor web, las relee y toca cada una a un WAV.
- Termina con `kit test backup ok`. El plan (instrumentos, ritmos, partes) está al principio de `tests/kit_test_backup.c`.

YELL es una versión de JIANT FM (Juan Jiant), basada en Felucca (Leo Kuroshita). GPL-3.0-only. No afiliado a M-VAVE.
