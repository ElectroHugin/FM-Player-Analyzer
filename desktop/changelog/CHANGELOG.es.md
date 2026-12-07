# Cambios

<!-- Spanish translation of CHANGELOG.md, shown in the app ("What's new").
     Only the newest versions are translated; older ones show in English. -->

## Unreleased

## 2.3.3 – 2026-12-07

- Mejor XI de FM27: los jugadores mantienen su banda entre las dos alineaciones (la izquierda sigue a la izquierda, la derecha a la derecha); solo los extremos de la línea de mediapuntas pueden intercambiarse. Se elige Estricto, Equilibrado (por defecto) o Libre, o línea por línea, en Ajustes → Plantilla y análisis → Alineación automática. Los puestos fijados con clic derecho no se limitan.
- Cuando dos alineaciones son casi iguales (hasta 2 DWRS para todo el equipo, ajustable), gana la que tiene más jugadores en sus demarcaciones naturales.
- Corregido: el margen DWRS para recorridos más cortos se guardaba como máximo en 1; ahora se mantienen valores hasta 20. La vista previa de la familiaridad con la demarcación en los ajustes ya no se corta.
- Corregido: algunas partidas guardadas de FM27 no se podían importar («the save layout … differs from the known builds»). Los jugadores creados durante una carrera podían ocultar el Unique ID de otros jugadores.

## 2.3.2 – 2026-12-06

- Nuevos idiomas de la interfaz: chino simplificado (简体中文, aportado por la comunidad), francés, italiano, español y ruso. Se eligen en el menú Idioma. Francés, italiano, español y ruso se tradujeron con una herramienta de IA y aún no los han revisado hablantes nativos; las correcciones son bienvenidas como incidencia Translation.
- Los textos que aún no están traducidos aparecen en inglés.
- Traducir la aplicación a más idiomas ahora es mucho más fácil: consulta TRANSLATING.md o abre una incidencia Translation.
- Los términos del juego (atributos, demarcaciones, pierna, personalidades, minutos acordados y más) siguen ahora los textos oficiales de cada versión idiomática del juego.
- Los nombres y abreviaturas de los roles de FM27 siguen el idioma de la interfaz, tal como en esa versión idiomática del juego. Tus tácticas y ajustes no cambian.
- Los valores de los jugadores siguen igualmente el idioma de la interfaz: atributos, personalidad, pierna, pierna buena y demarcaciones.
- El dinero puede mostrarse en libras, dólares estadounidenses, euros, francos suizos, yuanes chinos o rublos rusos (Idioma → Moneda), convertido con los tipos de cambio del propio juego. Por defecto la moneda corresponde al idioma de la interfaz. Los valores guardados no cambian.
- Para FM27 la importación ofrece ahora primero la partida. Las exportaciones HTML/CSV siguen funcionando como antes.
- Las exportaciones HTML/CSV se leen en todos los idiomas de juego admitidos (inglés, alemán, francés, italiano, chino simplificado, ruso, español). El idioma se reconoce por los encabezados de columna; también se puede fijar en Ajustes → Importación.
- Comprobación de actualizaciones opcional, desactivada por defecto: la aplicación pregunta una vez si puede buscar nuevas versiones al iniciarse. Solo pregunta a GitHub por la última versión y no envía datos sobre ti ni sobre tus partidas.
- Una nueva versión aparece como aviso con sus cambios y un botón de descarga que abre la página de la versión. No se instala nada automáticamente; una versión se puede omitir.
- Ajustes → Partidas → Actualizaciones: activa o desactiva la comprobación, incluye versiones de prueba o comprueba ahora.
- Tras una actualización, la aplicación muestra una vez las novedades, en el idioma de la interfaz. «No volver a mostrar» lo desactiva (también en Ajustes → Partidas → Actualizaciones); Ayuda → Novedades las muestra en cualquier momento. El aviso de actualización también muestra los cambios de la nueva versión en el idioma de la interfaz.
- Mejor XI de FM27: un jugador puede cubrir un puesto fuera de sus demarcaciones en una de las dos alineaciones, para que los puestos ya no queden vacíos solo porque nadie tiene ambas demarcaciones. El rol aparece rayado cuando su valor allí se reduce.
- El Mejor XI de FM27 usa de la partida la familiaridad de cada jugador con cada demarcación (1–20, los puntos de colores del juego). Desde 8 cuenta entero en un puesto, porque las pruebas con el motor de partidos de FM27 no muestran penalización a partir de ahí; de 7 a 5 su valor baja un poco y por debajo de 5 no juega ahí. Se ajusta en Ajustes → Plantilla y análisis. Las exportaciones sin estos valores mantienen el factor 0,80.
- Los atributos ocultos (Consistencia, Partidos importantes, Presión, Profesionalidad, Temperamento, Tendencia a lesionarse, Juego sucio, Polivalencia) se pueden leer de una partida de FM27 si lo pides: Ajustes → Importación, desactivado por defecto. Los perfiles de valoración DWRS pueden entonces ponderarlos; su peso sigue en 0 hasta que lo cambies. Los jugadores sin estos valores se valoran como antes.
- Los jugadores también se valoran para roles que no tienen asignados cuando la alineación los necesita.
- Mejor XI de FM27: los jugadores del equipo B también se pueden mover con clic derecho, como el once inicial.
- El margen DWRS para recorridos más cortos entre las dos alineaciones llega ahora hasta 20 (antes 1).
- Vista combinada: un puesto libre con y sin posesión aparece como un solo recuadro, y los puestos libres ya no dibujan líneas de unión.
- El perfil de valoración de FM27 «DWRS FM27 · harvestgreen22» usa las nuevas mediciones de harvestgreen22: niveles de atributo de 1 a 20 (antes hasta 18), partidos contra los 19 equipos de la Premier League con sus tácticas reales. Velocidad y Aceleración siguen contando más; Sacrificio cuenta menos, Recuperación física y Centros ya no cuentan, Decisiones ahora sí.
- Las partidas con este perfil pasan a los nuevos datos y se recalculan una vez. Los perfiles editados conservan tus cambios; «Restaurar original» da los nuevos datos.
