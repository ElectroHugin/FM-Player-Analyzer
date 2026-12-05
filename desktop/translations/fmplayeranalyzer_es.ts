<?xml version="1.0" encoding="utf-8"?>
<!DOCTYPE TS>
<TS version="2.1" language="es" sourcelanguage="en">
<context>
    <name>DepartureDialog</name>
    <message>
        <source>Resolve player departures</source>
        <translation>Resolver salidas de jugadores</translation>
    </message>
    <message>
        <source>These players are in the database at your club but were not in the uploaded squad file. By default they all count as departed and become free agents (FrA) — untick the ones who stayed, and enter a new club or &apos;Retired&apos; for the others where needed.</source>
        <translation>Estos jugadores están en la base de datos en tu club, pero no aparecían en el archivo de plantilla cargado. Por defecto cuentan todos como salidas y pasan a ser agentes libres (FrA): desmarca los que se quedaron e introduce, si hace falta, un nuevo club o &apos;Retired&apos; para los demás.</translation>
    </message>
    <message>
        <source>Mark all as departed</source>
        <translation>Marcar todos como salidas</translation>
    </message>
    <message>
        <source>Player</source>
        <translation>Jugador</translation>
    </message>
    <message>
        <source>Departed</source>
        <translation>Salida</translation>
    </message>
    <message>
        <source>New club / status</source>
        <translation>Nuevo club / estado</translation>
    </message>
    <message>
        <source>Type a new club or pick a status (FrA = free agent, Retired = end of career).</source>
        <translation>Escribe un nuevo club o elige un estado (FrA = agente libre, Retired = fin de carrera).</translation>
    </message>
    <message>
        <source>Confirm departures</source>
        <translation>Confirmar salidas</translation>
    </message>
</context>
<context>
    <name>DwrsColorScheme</name>
    <message>
        <source>Original (rainbow)</source>
        <translation>Original (arcoíris)</translation>
    </message>
    <message>
        <source>Rarity</source>
        <translation>Rareza</translation>
    </message>
    <message>
        <source>Traffic light</source>
        <translation>Semáforo</translation>
    </message>
    <message>
        <source>Colour-blind friendly</source>
        <translation>Apto para daltónicos</translation>
    </message>
    <message>
        <source>Subtle (purple)</source>
        <translation>Discreto (morado)</translation>
    </message>
</context>
<context>
    <name>ImportRunner</name>
    <message>
        <source>Preparing import…</source>
        <translation>Preparando la importación…</translation>
    </message>
    <message>
        <source>Creating backup…</source>
        <translation>Creando copia de seguridad…</translation>
    </message>
    <message>
        <source>Analyzing file…</source>
        <translation>Analizando el archivo…</translation>
    </message>
    <message>
        <source>Importing players… (%1/%2)</source>
        <translation>Importando jugadores… (%1/%2)</translation>
    </message>
    <message>
        <source>Assigning roles automatically…</source>
        <translation>Asignando roles automáticamente…</translation>
    </message>
    <message>
        <source>Saving DWRS ratings…</source>
        <translation>Guardando valoraciones DWRS…</translation>
    </message>
    <message>
        <source>Calculating DWRS ratings…</source>
        <translation>Calculando valoraciones DWRS…</translation>
    </message>
    <message>
        <source>Preparing results…</source>
        <translation>Preparando resultados…</translation>
    </message>
    <message>
        <source>%1 players imported (%2 of them new).</source>
        <translation>%1 jugadores importados (%2 de ellos nuevos).</translation>
    </message>
    <message>
        <source>Full export: players missing from it age by one export.</source>
        <translation>Exportación completa: los jugadores que no aparecen en ella envejecen una exportación.</translation>
    </message>
    <message>
        <source>Partial export: only the players it contains were refreshed, nobody ages.</source>
        <translation>Exportación parcial: solo se actualizaron los jugadores que contiene, nadie envejece.</translation>
    </message>
    <message>
        <source>Now 22, manual U21 decision lifted (needs a registration slot): %1</source>
        <translation>Ya con 22 años, se anula la decisión manual de Sub-21 (necesita una plaza de inscripción): %1</translation>
    </message>
    <message>
        <source>Roles were assigned automatically to %1 players.</source>
        <translation>Se asignaron roles automáticamente a %1 jugadores.</translation>
    </message>
    <message>
        <source>DWRS: %1 ratings calculated, %2 changed entries saved.</source>
        <translation>DWRS: %1 valoraciones calculadas, %2 entradas modificadas guardadas.</translation>
    </message>
    <message>
        <source>Export read in the game language %1.</source>
        <translation>Exportación leída en el idioma del juego %1.</translation>
    </message>
    <message>
        <source>In-game date %1: history recorded for %2 players.</source>
        <translation>Fecha del juego %1: historial registrado para %2 jugadores.</translation>
    </message>
    <message>
        <source>Backup failed: %1</source>
        <translation>Error al crear la copia de seguridad: %1</translation>
    </message>
    <message>
        <source>%1 malformed row(s) skipped (cell count did not match the header). Re-export the file from FM if needed.</source>
        <translation>%1 fila(s) defectuosa(s) omitida(s) (el número de celdas no coincidía con la cabecera). Vuelve a exportar el archivo desde FM si hace falta.</translation>
    </message>
    <message>
        <source>%1 row(s) without UID skipped.</source>
        <translation>%1 fila(s) sin UID omitida(s).</translation>
    </message>
    <message>
        <source>Duplicate UIDs in the file — only the last row was used: %1</source>
        <translation>UID duplicados en el archivo — solo se usó la última fila: %1</translation>
    </message>
    <message>
        <source>The column headers are in %1, but the game language of this save is set to %2. The export was read as %1. Set the game language to %1 or to Automatic in Settings → Import.</source>
        <translation>Las cabeceras de columna están en %1, pero el idioma del juego de esta partida está configurado en %2. La exportación se leyó como %1. Configura el idioma del juego en %1 o en Automático en Ajustes → Importación.</translation>
    </message>
    <message>
        <source>Unknown columns (ignored): %1</source>
        <translation>Columnas desconocidas (ignoradas): %1</translation>
    </message>
    <message>
        <source>Missing columns (these values are not updated): %1. Add them to the export view in FM if needed.</source>
        <translation>Columnas que faltan (estos valores no se actualizan): %1. Añádelas a la vista de exportación en FM si hace falta.</translation>
    </message>
    <message>
        <source>ID/name conflict skipped: %1. A numeric UID matches a known newgen ID, but the names differ.</source>
        <translation>Conflicto de ID/nombre omitido: %1. Un UID numérico coincide con un ID de regen conocido, pero los nombres no coinciden.</translation>
    </message>
    <message>
        <source>Name changed under a known UID: %1. FM may have reissued the ID to a new newgen — assigned roles and DWRS history may still belong to the old player.</source>
        <translation>Nombre cambiado bajo un UID conocido: %1. Puede que FM haya reasignado el ID a un nuevo regen — los roles asignados y el historial DWRS podrían seguir perteneciendo al jugador anterior.</translation>
    </message>
    <message>
        <source>Automatic role assignment failed: %1</source>
        <translation>Falló la asignación automática de roles: %1</translation>
    </message>
    <message>
        <source>The rating profile uses columns that are missing from this view: %1. Ratings are based on the remaining attributes; add the columns to the export view in FM.</source>
        <translation>El perfil de valoración usa columnas que faltan en esta vista: %1. Las valoraciones se basan en los atributos restantes; añade las columnas a la vista de exportación en FM.</translation>
    </message>
    <message>
        <source>DWRS calculation failed: %1</source>
        <translation>Falló el cálculo DWRS: %1</translation>
    </message>
    <message>
        <source>File could not be opened: %1</source>
        <translation>No se pudo abrir el archivo: %1</translation>
    </message>
    <message>
        <source>This FM version cannot import %1 files.</source>
        <translation>Esta versión de FM no puede importar archivos %1.</translation>
    </message>
    <message>
        <source>No &lt;table&gt; element found in the file.</source>
        <translation>No se encontró ningún elemento &lt;table&gt; en el archivo.</translation>
    </message>
    <message>
        <source>The first table row contains no column headers (&lt;th&gt;).</source>
        <translation>La primera fila de la tabla no contiene cabeceras de columna (&lt;th&gt;).</translation>
    </message>
    <message>
        <source>No header row found in the file.</source>
        <translation>No se encontró ninguna fila de cabecera en el archivo.</translation>
    </message>
    <message>
        <source>Too few columns (%1), at least 10 are expected.</source>
        <translation>Muy pocas columnas (%1), se esperan al menos 10.</translation>
    </message>
    <message>
        <source>Required column &apos;%1&apos; not found.</source>
        <translation>No se encontró la columna obligatoria &apos;%1&apos;.</translation>
    </message>
    <message>
        <source>No importable rows found (every row was missing the UID).</source>
        <translation>No se encontraron filas importables (a todas les faltaba el UID).</translation>
    </message>
    <message>
        <source>The file must contain exactly ONE player, but %1 rows were found.</source>
        <translation>El archivo debe contener exactamente UN jugador, pero se encontraron %1 filas.</translation>
    </message>
    <message>
        <source>Target player %1 not found.</source>
        <translation>No se encontró el jugador de destino %1.</translation>
    </message>
    <message>
        <source>The save could not be read. If the game is saving right now, wait a moment and try again. After an FM patch the analyzer may need an update.

Details: %1</source>
        <translation>No se pudo leer la partida. Si el juego está guardando ahora mismo, espera un momento y vuelve a intentarlo. Tras un parche de FM puede que el analizador necesite una actualización.

Detalles: %1</translation>
    </message>
</context>
<context>
    <name>MainWindow</name>
    <message>
        <source>Saving ratings …</source>
        <translation>Guardando valoraciones …</translation>
    </message>
</context>
<context>
    <name>Navigation</name>
    <message>
        <source>Players</source>
        <translation>Jugadores</translation>
    </message>
    <message>
        <source>Profile</source>
        <translation>Perfil</translation>
    </message>
    <message>
        <source>Comparison</source>
        <translation>Comparación</translation>
    </message>
    <message>
        <source>Edit</source>
        <translation>Editar</translation>
    </message>
    <message>
        <source>Assign Roles</source>
        <translation>Asignar roles</translation>
    </message>
    <message>
        <source>New Role</source>
        <translation>Nuevo rol</translation>
    </message>
    <message>
        <source>Tactics</source>
        <translation>Tácticas</translation>
    </message>
    <message>
        <source>MANAGEMENT</source>
        <translation>GESTIÓN</translation>
    </message>
    <message>
        <source>Roles &amp; Tactics</source>
        <translation>Roles y tácticas</translation>
    </message>
    <message>
        <source>Settings</source>
        <translation>Ajustes</translation>
    </message>
    <message>
        <source>NATIONAL TEAM</source>
        <translation>SELECCIÓN NACIONAL</translation>
    </message>
    <message>
        <source>Overview</source>
        <translation>Resumen</translation>
    </message>
    <message>
        <source>Squad</source>
        <translation>Plantilla</translation>
    </message>
    <message>
        <source>Selection</source>
        <translation>Convocatoria</translation>
    </message>
    <message>
        <source>Call-up Assistant</source>
        <translation>Asistente de convocatoria</translation>
    </message>
    <message>
        <source>Matrix</source>
        <translation>Matriz</translation>
    </message>
    <message>
        <source>Line-up</source>
        <translation>Alineación</translation>
    </message>
    <message>
        <source>Best XI</source>
        <translation>Mejor XI</translation>
    </message>
    <message>
        <source>Tactic Comparison</source>
        <translation>Comparación de tácticas</translation>
    </message>
    <message>
        <source>Development</source>
        <translation>Progresión</translation>
    </message>
    <message>
        <source>CLUB</source>
        <translation>CLUB</translation>
    </message>
    <message>
        <source>Starting XI &amp; B-Team</source>
        <translation>Once inicial y equipo B</translation>
    </message>
    <message>
        <source>Youth &amp; Second Team</source>
        <translation>Cantera y filial</translation>
    </message>
    <message>
        <source>Role Coverage</source>
        <translation>Cobertura de roles</translation>
    </message>
    <message>
        <source>Squad Registration</source>
        <translation>Inscripción de la plantilla</translation>
    </message>
    <message>
        <source>registration squad list squad registration</source>
        <translation>inscripción lista de inscritos inscripción de la plantilla registration squad list squad registration</translation>
    </message>
    <message>
        <source>Training &amp; Development</source>
        <translation>Entrenamiento y progresión</translation>
    </message>
    <message>
        <source>Training Plan</source>
        <translation>Plan de entrenamiento</translation>
    </message>
    <message>
        <source>Transfers</source>
        <translation>Traspasos</translation>
    </message>
    <message>
        <source>Signing Advisor</source>
        <translation>Asesor de fichajes</translation>
    </message>
    <message>
        <source>Loans &amp; Sales</source>
        <translation>Cesiones y ventas</translation>
    </message>
    <message>
        <source>SCOUTING</source>
        <translation>OJEO</translation>
    </message>
    <message>
        <source>Scouting</source>
        <translation>Ojeo</translation>
    </message>
    <message>
        <source>By Role</source>
        <translation>Por rol</translation>
    </message>
</context>
<context>
    <name>PlayerActions</name>
    <message>
        <source>Player</source>
        <translation>Jugador</translation>
    </message>
    <message>
        <source>Shortlist</source>
        <translation>Preselección</translation>
    </message>
    <message>
        <source>Registration</source>
        <translation>Inscripción</translation>
    </message>
    <message>
        <source>Home-grown (trained in the association)</source>
        <translation>Formado en el país (formado en la federación)</translation>
    </message>
    <message>
        <source>Club-grown (trained at the club)</source>
        <translation>Formado en el club (formado en el club)</translation>
    </message>
    <message>
        <source>yes</source>
        <translation>sí</translation>
    </message>
    <message>
        <source>no</source>
        <translation>no</translation>
    </message>
    <message>
        <source>unclear</source>
        <translation>incierto</translation>
    </message>
    <message>
        <source>U18 EU automatic by age (%1)</source>
        <translation>Sub-18 UE automático por edad (%1)</translation>
    </message>
    <message>
        <source>U18 EU: yes (needs no slot)</source>
        <translation>Sub-18 UE: sí (no necesita plaza)</translation>
    </message>
    <message>
        <source>U18 EU: no</source>
        <translation>Sub-18 UE: no</translation>
    </message>
    <message>
        <source>U21 automatic by age (%1)</source>
        <translation>Sub-21 automático por edad (%1)</translation>
    </message>
    <message>
        <source>U21: yes</source>
        <translation>Sub-21: sí</translation>
    </message>
    <message>
        <source>U21: no</source>
        <translation>Sub-21: no</translation>
    </message>
    <message>
        <source>Non-EU player</source>
        <translation>Jugador extracomunitario</translation>
    </message>
    <message>
        <source>The game counts him as a non-EU player. %1 allows at most %2 in the squad registration.</source>
        <translation>El juego lo cuenta como jugador extracomunitario. %1 permite como máximo %2 en la inscripción de la plantilla.</translation>
    </message>
    <message>
        <source>Minimum wage does not apply (e.g. loan)</source>
        <translation>No se aplica el salario mínimo (p. ej., cesión)</translation>
    </message>
    <message>
        <source>Can be registered in the game although the wage is below the minimum wage, e.g. a loan where your club pays only part of it. The wage budget still uses the wage from the export.</source>
        <translation>Puede inscribirse en el juego aunque el salario esté por debajo del mínimo, p. ej., una cesión en la que tu club solo paga una parte. El presupuesto salarial sigue usando el salario de la exportación.</translation>
    </message>
    <message>
        <source>Cannot be registered: %1</source>
        <translation>No se puede inscribir: %1</translation>
    </message>
    <message>
        <source>Not registered: %1</source>
        <translation>No inscrito: %1</translation>
    </message>
    <message>
        <source>League</source>
        <translation>Liga</translation>
    </message>
    <message>
        <source>Cannot be registered: European competitions</source>
        <translation>No se puede inscribir: competiciones europeas</translation>
    </message>
    <message>
        <source>👤 Open profile</source>
        <translation>👤 Abrir perfil</translation>
    </message>
    <message>
        <source>⚖️ Add to comparison</source>
        <translation>⚖️ Añadir a la comparación</translation>
    </message>
    <message>
        <source>✏️ Edit</source>
        <translation>✏️ Editar</translation>
    </message>
    <message>
        <source>Offer for sale</source>
        <translation>Poner en venta</translation>
    </message>
    <message>
        <source>Offer for loan</source>
        <translation>Ofrecer en cesión</translation>
    </message>
    <message>
        <source>★ On the shortlist</source>
        <translation>★ En la preselección</translation>
    </message>
    <message>
        <source>🚑 Long-term injured</source>
        <translation>🚑 Lesionado de larga duración</translation>
    </message>
    <message>
        <source>Not registered</source>
        <translation>No inscrito</translation>
    </message>
    <message>
        <source>Not registered for the league in the game. Best XI and Overview leave him out.</source>
        <translation>No inscrito para la liga en el juego. El Mejor XI y el Resumen lo dejan fuera.</translation>
    </message>
</context>
<context>
    <name>QObject</name>
    <message>
        <source>Startup failed:
%1</source>
        <translation>Error al iniciar:
%1</translation>
    </message>
    <message>
        <source>The last used save “%1” could not be opened:
%2</source>
        <translation>No se pudo abrir la última partida usada “%1”:
%2</translation>
    </message>
    <message>
        <source>Calculating DWRS ratings…</source>
        <translation>Calculando valoraciones DWRS…</translation>
    </message>
    <message>
        <source>Saving ratings …</source>
        <translation>Guardando valoraciones …</translation>
    </message>
    <message>
        <source>Freshness</source>
        <translation>Actualidad</translation>
    </message>
    <message>
        <source>Retired (%1)</source>
        <translation>Retired (%1)</translation>
    </message>
    <message>
        <source>stale (%1)</source>
        <translation>desactualizado (%1)</translation>
    </message>
    <message>
        <source>%1 ago</source>
        <translation>hace %1</translation>
    </message>
    <message>
        <source>current</source>
        <translation>actual</translation>
    </message>
</context>
<context>
    <name>RoleAnalysis</name>
    <message>
        <source>Good personality: %1</source>
        <translation>Buena personalidad: %1</translation>
    </message>
    <message>
        <source>Elite %1 (%2), key for %3</source>
        <translation>%1 de élite (%2), clave para %3</translation>
    </message>
    <message>
        <source>Strong %1 (%2), key for %3</source>
        <translation>%1 fuerte (%2), clave para %3</translation>
    </message>
    <message>
        <source>Elite %1 (%2)</source>
        <translation>%1 de élite (%2)</translation>
    </message>
    <message>
        <source>Strong %1 (%2)</source>
        <translation>%1 fuerte (%2)</translation>
    </message>
    <message>
        <source>Poor personality: %1</source>
        <translation>Mala personalidad: %1</translation>
    </message>
    <message>
        <source>Low %1 (%2), key for %3</source>
        <translation>%1 bajo (%2), clave para %3</translation>
    </message>
    <message>
        <source>Low %1 (%2)</source>
        <translation>%1 bajo (%2)</translation>
    </message>
</context>
<context>
    <name>SaveLibrary</name>
    <message>
        <source>Please enter a name.</source>
        <translation>Introduce un nombre.</translation>
    </message>
    <message>
        <source>The name must not contain these characters: \ / : * ? &quot; &lt; &gt; |</source>
        <translation>El nombre no puede contener estos caracteres: \\ / : * ? &quot; &lt; &gt; |</translation>
    </message>
    <message>
        <source>The name must not start or end with a dot.</source>
        <translation>El nombre no puede empezar ni terminar con un punto.</translation>
    </message>
    <message>
        <source>The name is too long (80 characters at most).</source>
        <translation>El nombre es demasiado largo (80 caracteres como máximo).</translation>
    </message>
    <message>
        <source>A save with this name already exists.</source>
        <translation>Ya existe una partida con este nombre.</translation>
    </message>
    <message>
        <source>The open save cannot be renamed. Open another one first.</source>
        <translation>La partida abierta no se puede renombrar. Abre otra primero.</translation>
    </message>
    <message>
        <source>The file %1 could not be renamed.</source>
        <translation>No se pudo renombrar el archivo %1.</translation>
    </message>
    <message>
        <source>The save could not be copied: %1</source>
        <translation>No se pudo copiar la partida: %1</translation>
    </message>
    <message>
        <source>The open save cannot be deleted. Open another one first.</source>
        <translation>La partida abierta no se puede eliminar. Abre otra primero.</translation>
    </message>
    <message>
        <source>No backup could be created before deleting, so nothing was deleted.

%1</source>
        <translation>No se pudo crear una copia de seguridad antes de eliminar, así que no se eliminó nada.

%1</translation>
    </message>
    <message>
        <source>The file %1 could not be deleted.</source>
        <translation>No se pudo eliminar el archivo %1.</translation>
    </message>
    <message>
        <source>The file could not be copied into the data folder: %1</source>
        <translation>No se pudo copiar el archivo a la carpeta de datos: %1</translation>
    </message>
</context>
<context>
    <name>ThemePresets</name>
    <message>
        <source>Club-neutral (default)</source>
        <translation>Neutral (predeterminado)</translation>
    </message>
</context>
<context>
    <name>TrainingProfileEditor</name>
    <message>
        <source>always</source>
        <translation>siempre</translation>
    </message>
</context>
<context>
    <name>fm::AboutDialog</name>
    <message>
        <source>About %1</source>
        <translation>Acerca de %1</translation>
    </message>
    <message>
        <source>Version %1</source>
        <translation>Versión %1</translation>
    </message>
    <message>
        <source>Role ratings, Best XI, signing advice and talent analysis for the Football Manager series.</source>
        <translation>Valoraciones de roles, Mejor XI, consejos de fichajes y análisis de talento para la serie Football Manager.</translation>
    </message>
    <message>
        <source>Developed by &lt;b&gt;ElectroHugin&lt;/b&gt;</source>
        <translation>Desarrollado por &lt;b&gt;ElectroHugin&lt;/b&gt;</translation>
    </message>
    <message>
        <source>Support</source>
        <translation>Soporte</translation>
    </message>
    <message>
        <source>Found a bug or have an idea? Please open an issue on GitHub. That keeps everything in one place, and others can find the answer later too.</source>
        <translation>¿Has encontrado un error o tienes una idea? Abre una issue en GitHub. Así todo queda en un solo sitio y otros también pueden encontrar la respuesta más tarde.</translation>
    </message>
    <message>
        <source>What belongs in an issue?</source>
        <translation>¿Qué debe incluir una issue?</translation>
    </message>
    <message>
        <source>• App version and operating system (“Copy system info” button below)&lt;br&gt;• Football Manager version and which export (squad, shortlist, search)&lt;br&gt;• What you did, what happened and what you expected&lt;br&gt;• If possible, a screenshot or the affected export file</source>
        <translation>• Versión de la app y sistema operativo (botón “Copiar información del sistema” abajo)&lt;br&gt;• Versión de Football Manager y qué exportación (plantilla, preselección, búsqueda)&lt;br&gt;• Qué hiciste, qué pasó y qué esperabas&lt;br&gt;• Si es posible, una captura de pantalla o el archivo de exportación afectado</translation>
    </message>
    <message>
        <source>For everything else, by e-mail:</source>
        <translation>Para todo lo demás, por correo electrónico:</translation>
    </message>
    <message>
        <source>E-mail address (as an image)</source>
        <translation>Dirección de correo (como imagen)</translation>
    </message>
    <message>
        <source>The address is an image on purpose so spam bots can’t read it. Please type it in by hand.</source>
        <translation>La dirección es una imagen a propósito para que los bots de spam no puedan leerla. Escríbela a mano.</translation>
    </message>
    <message>
        <source>© 2026 ElectroHugin · Free software under the GNU GPL v3&lt;br&gt;Not officially affiliated with Sports Interactive or SEGA.</source>
        <translation>© 2026 ElectroHugin · Software libre bajo la GNU GPL v3&lt;br&gt;Sin relación oficial con Sports Interactive ni SEGA.</translation>
    </message>
    <message>
        <source>Close</source>
        <translation>Cerrar</translation>
    </message>
    <message>
        <source>Copy system info</source>
        <translation>Copiar información del sistema</translation>
    </message>
    <message>
        <source>Copy version, Qt and operating system to the clipboard for an issue</source>
        <translation>Copia la versión, Qt y el sistema operativo al portapapeles para una issue</translation>
    </message>
    <message>
        <source>Copied ✓</source>
        <translation>Copiado ✓</translation>
    </message>
</context>
<context>
    <name>fm::AppContext</name>
    <message>
        <source>Data folder %1 could not be created.</source>
        <translation>No se pudo crear la carpeta de datos %1.</translation>
    </message>
    <message>
        <source>A save named “%1” already exists.</source>
        <translation>Ya existe una partida llamada “%1”.</translation>
    </message>
    <message>
        <source>Roles and tactics for %1 could not be loaded (%2).</source>
        <translation>No se pudieron cargar los roles y tácticas de %1 (%2).</translation>
    </message>
    <message>
        <source>No save is open.</source>
        <translation>No hay ninguna partida abierta.</translation>
    </message>
    <message>
        <source>My weights (%1)</source>
        <translation>Mis pesos (%1)</translation>
    </message>
    <message>
        <source>Taken over from the previous weights of this save.</source>
        <translation>Tomado de los pesos anteriores de esta partida.</translation>
    </message>
    <message>
        <source>The rating profile was not found.</source>
        <translation>No se encontró el perfil de valoración.</translation>
    </message>
    <message>
        <source>The profile does not match this save&apos;s Football Manager version.</source>
        <translation>El perfil no corresponde a la versión de Football Manager de esta partida.</translation>
    </message>
    <message>
        <source>The profile could not be activated.</source>
        <translation>No se pudo activar el perfil.</translation>
    </message>
    <message>
        <source>The Football Manager version is tied to the save once it contains players. Please create a new save for a different version.</source>
        <translation>La versión de Football Manager queda ligada a la partida en cuanto contiene jugadores. Crea una nueva partida para otra versión.</translation>
    </message>
</context>
<context>
    <name>fm::AssignRolesPage</name>
    <message>
        <source>Assign Roles</source>
        <translation>Asignar roles</translation>
    </message>
    <message>
        <source>All Players</source>
        <translation>Todos los jugadores</translation>
    </message>
    <message>
        <source>Players without roles</source>
        <translation>Jugadores sin roles</translation>
    </message>
    <message>
        <source>Not from my club</source>
        <translation>No son de mi club</translation>
    </message>
    <message>
        <source>Without roles, not from my club</source>
        <translation>Sin roles, no son de mi club</translation>
    </message>
    <message>
        <source>Search by name…</source>
        <translation>Buscar por nombre…</translation>
    </message>
    <message>
        <source>Filter:</source>
        <translation>Filtro:</translation>
    </message>
    <message>
        <source>Club:</source>
        <translation>Club:</translation>
    </message>
    <message>
        <source>Position:</source>
        <translation>Posición:</translation>
    </message>
    <message>
        <source>Add missing default roles</source>
        <translation>Añadir roles predeterminados que faltan</translation>
    </message>
    <message>
        <source>Adds the default roles of their current positions to all players (like the import). Existing and manually set roles are kept.</source>
        <translation>Añade a todos los jugadores los roles predeterminados de sus posiciones actuales (como la importación). Se conservan los roles existentes y los definidos a mano.</translation>
    </message>
    <message>
        <source>⚠️ Auto-assign (ALL players)</source>
        <translation>⚠️ Asignar automáticamente (TODOS los jugadores)</translation>
    </message>
    <message>
        <source>Resets the roles of ALL players to the default roles of their positions — manually adjusted roles are lost.</source>
        <translation>Restablece los roles de TODOS los jugadores a los roles predeterminados de sus posiciones — se pierden los roles ajustados a mano.</translation>
    </message>
    <message>
        <source>Save Changes</source>
        <translation>Guardar cambios</translation>
    </message>
    <message>
        <source>Select a player in the table to edit roles.</source>
        <translation>Selecciona un jugador en la tabla para editar sus roles.</translation>
    </message>
    <message>
        <source>Name</source>
        <translation>Nombre</translation>
    </message>
    <message>
        <source>Age</source>
        <translation>Edad</translation>
    </message>
    <message>
        <source>Position</source>
        <translation>Posición</translation>
    </message>
    <message>
        <source>Club</source>
        <translation>Club</translation>
    </message>
    <message>
        <source>Assigned Roles</source>
        <translation>Roles asignados</translation>
    </message>
    <message>
        <source>All</source>
        <translation>Todos</translation>
    </message>
    <message>
        <source>%1 players with unsaved changes</source>
        <translation>%1 jugadores con cambios sin guardar</translation>
    </message>
    <message>
        <source>Roles</source>
        <translation>Roles</translation>
    </message>
    <message>
        <source>No changes to save.</source>
        <translation>No hay cambios que guardar.</translation>
    </message>
    <message>
        <source>Updated roles for %1 players and recalculated DWRS.</source>
        <translation>Roles actualizados para %1 jugadores y DWRS recalculado.</translation>
    </message>
    <message>
        <source>Auto-assign</source>
        <translation>Asignar automáticamente</translation>
    </message>
    <message>
        <source>All players already have the default roles of their positions.</source>
        <translation>Todos los jugadores ya tienen los roles predeterminados de sus posiciones.</translation>
    </message>
    <message>
        <source>Assigned roles to %1 players and recalculated DWRS.</source>
        <translation>Roles asignados a %1 jugadores y DWRS recalculado.</translation>
    </message>
    <message>
        <source>Really reset the roles of ALL players based on their positions? Manually adjusted roles will be lost.</source>
        <translation>¿Restablecer de verdad los roles de TODOS los jugadores según sus posiciones? Se perderán los roles ajustados a mano.</translation>
    </message>
    <message>
        <source>No players to update.</source>
        <translation>No hay jugadores que actualizar.</translation>
    </message>
</context>
<context>
    <name>fm::BestXiPage</name>
    <message>
        <source>From Best XI: replacement for %1 (%2).</source>
        <translation>Desde el Mejor XI: sustituto para %1 (%2).</translation>
    </message>
    <message>
        <source>From Best XI: free place %1.</source>
        <translation>Desde el Mejor XI: puesto libre %1.</translation>
    </message>
    <message>
        <source>🔍 Search in scouting (%1)</source>
        <translation>🔍 Buscar en el ojeo (%1)</translation>
    </message>
    <message>
        <source>From Best XI: bridge of %1 (in possession %2, out of possession %3).</source>
        <translation>Desde el Mejor XI: enlace de %1 (con posesión %2, sin posesión %3).</translation>
    </message>
    <message>
        <source>🔍 Search bridge in scouting (in possession %1, out of possession %2)</source>
        <translation>🔍 Buscar enlace en el ojeo (con posesión %1, sin posesión %2)</translation>
    </message>
    <message>
        <source>From Best XI: free places in possession %1 and out of possession %2.</source>
        <translation>Desde el Mejor XI: puestos libres con posesión %1 y sin posesión %2.</translation>
    </message>
    <message>
        <source>🔍 Search bridge in scouting – choose the place out of possession</source>
        <translation>🔍 Buscar enlace en el ojeo – elige el puesto sin posesión</translation>
    </message>
    <message>
        <source>🔍 Search bridge in scouting – choose the place in possession</source>
        <translation>🔍 Buscar enlace en el ojeo – elige el puesto con posesión</translation>
    </message>
    <message>
        <source>From Best XI: free place in possession %1.</source>
        <translation>Desde el Mejor XI: puesto libre con posesión %1.</translation>
    </message>
    <message>
        <source>From Best XI: free place out of possession %1.</source>
        <translation>Desde el Mejor XI: puesto libre sin posesión %1.</translation>
    </message>
    <message>
        <source>🔍 Search in possession only (%1)</source>
        <translation>🔍 Buscar solo con posesión (%1)</translation>
    </message>
    <message>
        <source>🔍 Search out of possession only (%1)</source>
        <translation>🔍 Buscar solo sin posesión (%1)</translation>
    </message>
    <message>
        <source>Free place %1</source>
        <translation>Puesto libre %1</translation>
    </message>
    <message>
        <source>If a starter is unavailable, the table shows the best evaluated cover plan: exactly one player comes on, and the others may swap their places in and out of possession for it. “Who covers” names who fills the vacated places, even when that is a teammate who moves across. “Full bridge” means the incoming player takes both places. Manually set places and a starting XI limit still apply. The tooltip shows further options.</source>
        <translation>Si falta un titular, la tabla muestra el mejor plan de sustitución evaluado: entra exactamente un jugador y los demás pueden intercambiar sus puestos con posesión y sin posesión para ello. “Quién cubre” indica quién ocupa los puestos que quedan libres, aunque sea un compañero que se desplaza. “Enlace completo” significa que el que entra ocupa ambos puestos. Los puestos fijados a mano y un límite del once inicial siguen aplicándose. La información emergente muestra más opciones.</translation>
    </message>
    <message>
        <source>If a starter is unavailable, the table shows the best evaluated cover plan: exactly one player comes on, and the others may swap places for it. “Who covers” names who fills the vacated place. A starting XI limit still applies. The tooltip shows further options.</source>
        <translation>Si falta un titular, la tabla muestra el mejor plan de sustitución evaluado: entra exactamente un jugador y los demás pueden intercambiar sus puestos para ello. “Quién cubre” indica quién ocupa el puesto que queda libre. Un límite del once inicial sigue aplicándose. La información emergente muestra más opciones.</translation>
    </message>
    <message>
        <source>IP %1 · OOP %2</source>
        <translation>CP %1 · SP %2</translation>
    </message>
    <message>
        <source>IP %1 → %2</source>
        <translation>CB %1 → %2</translation>
    </message>
    <message>
        <source>OOP %1 → %2</source>
        <translation>SB %1 → %2</translation>
    </message>
    <message>
        <source>none</source>
        <translation>ninguno</translation>
    </message>
    <message>
        <source>nobody</source>
        <translation>nadie</translation>
    </message>
    <message>
        <source>%1 (comes on)</source>
        <translation>%1 (entra)</translation>
    </message>
    <message>
        <source>%1 (moves from %2)</source>
        <translation>%1 (se mueve desde %2)</translation>
    </message>
    <message>
        <source>IP %1: %2 · OOP %3: %4</source>
        <translation>CB %1: %2 · SB %3: %4</translation>
    </message>
    <message>
        <source>— nobody fits —</source>
        <translation>— no encaja nadie —</translation>
    </message>
    <message>
        <source>%1: %2, moves: %3, XI %4</source>
        <translation>%1: %2, movimientos: %3, XI %4</translation>
    </message>
    <message>
        <source>Further solutions:</source>
        <translation>Otras soluciones:</translation>
    </message>
    <message>
        <source>%1 (full bridge)</source>
        <translation>%1 (enlace completo)</translation>
    </message>
    <message>
        <source>No full XI available</source>
        <translation>No hay un XI completo disponible</translation>
    </message>
    <message>
        <source>Place stays empty</source>
        <translation>El puesto queda vacío</translation>
    </message>
    <message>
        <source>Best XI</source>
        <translation>Mejor XI</translation>
    </message>
    <message>
        <source>Tactic:</source>
        <translation>Táctica:</translation>
    </message>
    <message>
        <source>＋ Own tactic</source>
        <translation>＋ Táctica propia</translation>
    </message>
    <message>
        <source>The bundled tactics are only examples. Create your own in the tactic editor; updates leave them untouched.</source>
        <translation>Las tácticas incluidas son solo ejemplos. Crea las tuyas en el editor de tácticas; las actualizaciones no las tocan.</translation>
    </message>
    <message>
        <source>Competition:</source>
        <translation>Competición:</translation>
    </message>
    <message>
        <source>Limits the first team to the players eligible in the competition: the saved squad list (Squad → Squad Registration) plus everyone who may play without a slot. In the cup everyone may play.</source>
        <translation>Limita el primer equipo a los jugadores aptos en la competición: la lista guardada (Plantilla → Inscripción de la plantilla) más todos los que pueden jugar sin plaza. En la copa pueden jugar todos.</translation>
    </message>
    <message>
        <source>Provably optimal</source>
        <translation>Óptimo demostrable</translation>
    </message>
    <message>
        <source>Show or hide how the line-up is computed</source>
        <translation>Mostrar u ocultar cómo se calcula la alineación</translation>
    </message>
    <message>
        <source>Please choose your club first (Overview or Settings).</source>
        <translation>Elige primero tu club (Resumen o Ajustes).</translation>
    </message>
    <message>
        <source>Click a name to open the player menu (e.g. to mark him fit again).</source>
        <translation>Haz clic en un nombre para abrir el menú del jugador (p. ej., para marcarlo de nuevo como apto).</translation>
    </message>
    <message>
        <source>Plan them in anyway</source>
        <translation>Incluirlos de todos modos</translation>
    </message>
    <message>
        <source>Shows the line-up as if everyone were fit. The table keeps comparing all fit against without the injured.</source>
        <translation>Muestra la alineación como si todos estuvieran aptos. La tabla sigue comparando todos aptos con sin lesionados.</translation>
    </message>
    <message>
        <source>Team</source>
        <translation>Equipo</translation>
    </message>
    <message>
        <source>Slot</source>
        <translation>Puesto</translation>
    </message>
    <message>
        <source>Role</source>
        <translation>Rol</translation>
    </message>
    <message>
        <source>All fit</source>
        <translation>Todos aptos</translation>
    </message>
    <message>
        <source>DWRS</source>
        <translation>DWRS</translation>
    </message>
    <message>
        <source>Without injured</source>
        <translation>Sin lesionados</translation>
    </message>
    <message>
        <source>Δ</source>
        <translation>Δ</translation>
    </message>
    <message>
        <source>Starting XI</source>
        <translation>Once inicial</translation>
    </message>
    <message>
        <source>B-Team</source>
        <translation>Equipo B</translation>
    </message>
    <message>
        <source>Combined</source>
        <translation>Combinado</translation>
    </message>
    <message>
        <source>In possession</source>
        <translation>Con posesión</translation>
    </message>
    <message>
        <source>Out of possession</source>
        <translation>Sin posesión</translation>
    </message>
    <message>
        <source>Both</source>
        <translation>Ambos</translation>
    </message>
    <message>
        <source>Combined: Starting XI and B-team side by side, with the selected team on the left. On narrow screens only the selected team is shown. Each player sits between his two positions. Both: in and out of possession for the selected team.</source>
        <translation>Combinado: once inicial y equipo B uno al lado del otro, con el equipo seleccionado a la izquierda. En pantallas estrechas solo se muestra el equipo seleccionado. Cada jugador se sitúa entre sus dos posiciones. Ambos: con posesión y sin posesión para el equipo seleccionado.</translation>
    </message>
    <message>
        <source>Restore suggestion</source>
        <translation>Restaurar sugerencia</translation>
    </message>
    <message>
        <source>Starting XI · Combined</source>
        <translation>Once inicial · Combinado</translation>
    </message>
    <message>
        <source>B-Team · Combined</source>
        <translation>Equipo B · Combinado</translation>
    </message>
    <message>
        <source>Squad depth: a starter is missing</source>
        <translation>Fondo de armario: falta un titular</translation>
    </message>
    <message>
        <source>Unavailable</source>
        <translation>No disponible</translation>
    </message>
    <message>
        <source>Places</source>
        <translation>Puestos</translation>
    </message>
    <message>
        <source>Comes on</source>
        <translation>Entra</translation>
    </message>
    <message>
        <source>Plays at</source>
        <translation>Juega en</translation>
    </message>
    <message>
        <source>XI change</source>
        <translation>Cambio en el XI</translation>
    </message>
    <message>
        <source>Who covers</source>
        <translation>Quién cubre</translation>
    </message>
    <message>
        <source>Other moves</source>
        <translation>Otros movimientos</translation>
    </message>
    <message>
        <source>Who fills the vacated places: the incoming player or a teammate who moves across for it.</source>
        <translation>Quién ocupa los puestos que quedan libres: el que entra o un compañero que se desplaza para ello.</translation>
    </message>
    <message>
        <source>How the value of the whole starting XI (sum of DWRS) changes compared with the XI shown.</source>
        <translation>Cómo cambia el valor de todo el once inicial (suma de DWRS) respecto al XI mostrado.</translation>
    </message>
    <message>
        <source>Reserve options per role</source>
        <translation>Opciones de reserva por rol</translation>
    </message>
    <message>
        <source>In possession (IP)</source>
        <translation>Con posesión (CP)</translation>
    </message>
    <message>
        <source>Out of possession (OOP)</source>
        <translation>Sin posesión (SP)</translation>
    </message>
    <message>
        <source>Name</source>
        <translation>Nombre</translation>
    </message>
    <message>
        <source>Age</source>
        <translation>Edad</translation>
    </message>
    <message>
        <source>Suitability</source>
        <translation>Idoneidad</translation>
    </message>
    <message>
        <source>First Team</source>
        <translation>Primer equipo</translation>
    </message>
    <message>
        <source>Second Team XI</source>
        <translation>XI del filial</translation>
    </message>
    <message>
        <source>Youth XI</source>
        <translation>XI juvenil</translation>
    </message>
    <message>
        <source>Manage these players under Transfers → Loans &amp; Sales.</source>
        <translation>Gestiona a estos jugadores en Traspasos → Cesiones y ventas.</translation>
    </message>
    <message>
        <source>Promising talents to loan out (by talent score)</source>
        <translation>Talentos prometedores para ceder (por puntuación de talento)</translation>
    </message>
    <message>
        <source>Position</source>
        <translation>Posición</translation>
    </message>
    <message>
        <source>Best Role</source>
        <translation>Mejor rol</translation>
    </message>
    <message>
        <source>Best DWRS</source>
        <translation>Mejor DWRS</translation>
    </message>
    <message>
        <source>Talent</source>
        <translation>Talento</translation>
    </message>
    <message>
        <source>Det</source>
        <translation>Det</translation>
    </message>
    <message>
        <source>Wor</source>
        <translation>Sac</translation>
    </message>
    <message>
        <source>Transfer</source>
        <translation>Traspaso</translation>
    </message>
    <message>
        <source>Loan</source>
        <translation>Cesión</translation>
    </message>
    <message>
        <source>Surplus players for sale / release</source>
        <translation>Jugadores sobrantes en venta / para rescindir</translation>
    </message>
    <message>
        <source>Youth &amp;&amp; Second Team</source>
        <translation>Cantera &amp;&amp; filial</translation>
    </message>
    <message>
        <source>Signing Advisor</source>
        <translation>Asesor de fichajes</translation>
    </message>
    <message>
        <source>Starting XI and B-team are computed together as an assignment problem with the Hungarian algorithm (Kuhn–Munkres): players are assigned to positions one to one so that the sum of the ratings is maximal. No other line-up has a stronger starting XI, and of all equally strong ones you get the strongest B-team — versatile players play where their absence costs least. Based on the DWRS per role, weighted by playing time and natural position; primary roles are respected.</source>
        <translation>El once inicial y el equipo B se calculan juntos como un problema de asignación con el algoritmo húngaro (Kuhn–Munkres): los jugadores se asignan a las posiciones uno a uno de modo que la suma de las valoraciones sea máxima. Ninguna otra alineación tiene un once inicial más fuerte y, de todas las igual de fuertes, obtienes el equipo B más fuerte — los jugadores polivalentes juegan donde su ausencia cuesta menos. Basado en el DWRS por rol, ponderado por tiempo de juego y posición natural; se respetan los roles principales.</translation>
    </message>
    <message>
        <source>%1 (squad list)</source>
        <translation>%1 (lista de inscritos)</translation>
    </message>
    <message>
        <source>%1 (all players)</source>
        <translation>%1 (todos los jugadores)</translation>
    </message>
    <message>
        <source>League</source>
        <translation>Liga</translation>
    </message>
    <message>
        <source>Champions / Europa / Conference League (list A + B)</source>
        <translation>Champions / Europa / Conference League (lista A + B)</translation>
    </message>
    <message>
        <source>Cup</source>
        <translation>Copa</translation>
    </message>
    <message>
        <source>Not registered, left out: %1</source>
        <translation>No inscritos, fuera: %1</translation>
    </message>
    <message>
        <source>All first-team players are eligible.</source>
        <translation>Todos los jugadores del primer equipo son aptos.</translation>
    </message>
    <message>
        <source>%1 first-team players are not registered and are left out.</source>
        <translation>%1 jugadores del primer equipo no están inscritos y quedan fuera.</translation>
    </message>
    <message>
        <source>Without the squad list these would be in the starting XI or B-team: %1</source>
        <translation>Sin la lista de inscritos, estos estarían en el once inicial o en el equipo B: %1</translation>
    </message>
    <message>
        <source>No squad list saved for this competition yet — Best XI uses all players. Save it under Squad → Squad Registration.</source>
        <translation>Todavía no hay una lista de inscritos guardada para esta competición — el Mejor XI usa a todos los jugadores. Guárdala en Plantilla → Inscripción de la plantilla.</translation>
    </message>
    <message>
        <source>At most %1 non-EU players in the starting XI (marked: %2).</source>
        <translation>Como máximo %1 jugadores extracomunitarios en el once inicial (marcados: %2).</translation>
    </message>
    <message>
        <source>%1 non-EU players in the starting XI, at most %2 are allowed.</source>
        <translation>%1 jugadores extracomunitarios en el once inicial, se permiten como máximo %2.</translation>
    </message>
    <message>
        <source>How the team is picked</source>
        <translation>Cómo se elige el equipo</translation>
    </message>
    <message>
        <source>OOP: %1</source>
        <translation>SP: %1</translation>
    </message>
    <message>
        <source>IP: %1</source>
        <translation>CP: %1</translation>
    </message>
    <message>
        <source>%1 % in possession · %2 % out of possession. Within the DWRS allowance, manual side preferences come first, then short paths. Right-click to move.
DWRS change from the assignment: Starting XI %3 · B-Team %4. Allowance per team: %5.</source>
        <translation>%1 % con posesión · %2 % sin posesión. Dentro del margen DWRS, primero cuentan las preferencias de banda manuales y después los recorridos cortos. Clic derecho para mover.
Cambio de DWRS respecto a la asignación: once inicial %3 · equipo B %4. Margen por equipo: %5.</translation>
    </message>
    <message>
        <source>Hatched role: the player is not fully familiar with this position, so his value there is lowered (Settings → Squad and analysis).</source>
        <translation>Rol rayado: el jugador no domina del todo esta demarcación, así que su valor ahí es menor (Ajustes → Plantilla y análisis).</translation>
    </message>
    <message>
        <source>Hatched role: the player does not have this position and stands in there (value × %1, Settings → Squad and analysis).</source>
        <translation>Rol rayado: el jugador no tiene esta demarcación y cubre ese puesto (valor × %1, Ajustes → Plantilla y análisis).</translation>
    </message>
    <message>
        <source>Second Team XI (from main club surplus)</source>
        <translation>XI del filial (con los sobrantes del primer club)</translation>
    </message>
    <message>
        <source>Second Team XI (%1)</source>
        <translation>XI del filial (%1)</translation>
    </message>
    <message>
        <source>↔ Change in-possession place (now %1)</source>
        <translation>↔ Cambiar puesto con posesión (ahora %1)</translation>
    </message>
    <message>
        <source>↔ Change out-of-possession place (now %1)</source>
        <translation>↔ Cambiar puesto sin posesión (ahora %1)</translation>
    </message>
    <message>
        <source>No other place possible (position missing)</source>
        <translation>No hay otro puesto posible (falta la posición)</translation>
    </message>
    <message>
        <source>Place · swap with · DWRS points of the XI</source>
        <translation>Puesto · intercambiar con · puntos DWRS del XI</translation>
    </message>
    <message>
        <source>%1 (free) · %2</source>
        <translation>%1 (libre) · %2</translation>
    </message>
    <message>
        <source>%1 · %2 · %3</source>
        <translation>%1 · %2 · %3</translation>
    </message>
    <message>
        <source>↺ Leave %1 to the analyzer again</source>
        <translation>↺ Dejar %1 de nuevo al analizador</translation>
    </message>
    <message>
        <source>↺ Restore the analyzer&apos;s suggestion (%1)</source>
        <translation>↺ Restaurar la sugerencia del analizador (%1)</translation>
    </message>
    <message>
        <source>Planned in despite injury: %1.</source>
        <translation>Incluidos pese a la lesión: %1.</translation>
    </message>
    <message>
        <source>Not planned in: %1.</source>
        <translation>No incluidos: %1.</translation>
    </message>
    <message>
        <source>Starting XI and B-team stay just as strong.</source>
        <translation>El once inicial y el equipo B siguen igual de fuertes.</translation>
    </message>
    <message>
        <source>This is how the squad makes up for it — starting XI %1, B-team %2 DWRS points (sum over all positions):</source>
        <translation>Así lo compensa la plantilla — once inicial %1, equipo B %2 puntos DWRS (suma de todas las posiciones):</translation>
    </message>
    <message>
        <source>Long-term injured (%1)</source>
        <translation>Lesionados de larga duración (%1)</translation>
    </message>
    <message>
        <source>— unfilled —</source>
        <translation>— sin cubrir —</translation>
    </message>
    <message>
        <source>%1 (injured)</source>
        <translation>%1 (lesionado)</translation>
    </message>
    <message>
        <source>yes</source>
        <translation>sí</translation>
    </message>
    <message>
        <source>no</source>
        <translation>no</translation>
    </message>
    <message>
        <source>No further players suitable as depth options for this tactic.</source>
        <translation>No hay más jugadores adecuados como opciones de fondo de armario para esta táctica.</translation>
    </message>
    <message numerus="yes">
        <source>Adjusted by hand (%n players). DWRS change from the suggestion: Starting XI %1 · B-Team %2.</source>
        <translation>
            <numerusform>Ajustado a mano (%n jugador). Cambio de DWRS respecto a la sugerencia: once inicial %1 · equipo B %2.</numerusform>
            <numerusform>Ajustado a mano (%n jugadores). Cambio de DWRS respecto a la sugerencia: once inicial %1 · equipo B %2.</numerusform>
        </translation>
    </message>
    <message>
        <source>Place · swap with · DWRS points of the B-Team</source>
        <translation>Puesto · intercambiar con · puntos DWRS del equipo B</translation>
    </message>
    <message>
        <source>Line-up settings →</source>
        <translation>Ajustes de alineación →</translation>
    </message>
    <message>
        <source>Side switches, specialist allowance and position familiarity (Settings → Squad and analysis)</source>
        <translation>Cambios de banda, margen para especialistas y familiaridad con la demarcación (Ajustes → Plantilla y análisis)</translation>
    </message>
    <message>
        <source>Player selection considers both phases, playing time and natural positions. Players keep their side between the two line-ups as set under side switches; when two teams are almost level, the one with more natural specialists wins. Within the configured DWRS allowance, the same players are assigned by manual side preferences first, then short paths between phases. Pinned positions are kept.</source>
        <translation>La selección de jugadores tiene en cuenta ambas fases, los minutos y las demarcaciones naturales. Los jugadores mantienen su banda entre las dos alineaciones según lo ajustado en cambios de banda; cuando dos equipos están casi igualados, gana el que tiene más especialistas de verdad. Dentro del margen DWRS configurado, los mismos jugadores se reparten primero según las preferencias de banda manuales y después según los recorridos más cortos entre fases. Las demarcaciones fijadas se mantienen.</translation>
    </message>
    <message>
        <source>Strict</source>
        <translation>Estricto</translation>
    </message>
    <message>
        <source>Balanced</source>
        <translation>Equilibrado</translation>
    </message>
    <message>
        <source>Free</source>
        <translation>Libre</translation>
    </message>
    <message>
        <source>Custom</source>
        <translation>Personalizado</translation>
    </message>
    <message>
        <source>Side switches between the line-ups: %1.</source>
        <translation>Cambios de banda entre las alineaciones: %1.</translation>
    </message>
    <message numerus="yes">
        <source>%n place(s) stay empty. A lower familiarity cut-off lets more players stand in.</source>
        <translation>
            <numerusform>%n puesto queda vacío. Un umbral de familiaridad más bajo permite que más jugadores cubran puestos.</numerusform>
            <numerusform>%n puestos quedan vacíos. Un umbral de familiaridad más bajo permite que más jugadores cubran puestos.</numerusform>
        </translation>
    </message>
</context>
<context>
    <name>fm::ColumnChooser</name>
    <message>
        <source>Columns…</source>
        <translation>Columnas…</translation>
    </message>
    <message>
        <source>Show or hide columns. Also by right-clicking the table header.</source>
        <translation>Mostrar u ocultar columnas. También con clic derecho en la cabecera de la tabla.</translation>
    </message>
    <message>
        <source>Show all columns</source>
        <translation>Mostrar todas las columnas</translation>
    </message>
    <message>
        <source>Restore default</source>
        <translation>Restaurar predeterminado</translation>
    </message>
    <message>
        <source>All in-possession roles (IP)</source>
        <translation>Todos los roles con posesión (CP)</translation>
    </message>
    <message>
        <source>All out-of-possession roles (OOP)</source>
        <translation>Todos los roles sin posesión (SP)</translation>
    </message>
</context>
<context>
    <name>fm::CommandPalette</name>
    <message>
        <source>Search players, pages or actions …</source>
        <translation>Buscar jugadores, páginas o acciones …</translation>
    </message>
    <message>
        <source>↑↓ select   ·   Enter open   ·   Esc close</source>
        <translation>↑↓ seleccionar   ·   Intro abrir   ·   Esc cerrar</translation>
    </message>
    <message>
        <source>Nothing found</source>
        <translation>No se encontró nada</translation>
    </message>
</context>
<context>
    <name>fm::Currency</name>
    <message>
        <source>British pound</source>
        <translation>Libra esterlina</translation>
    </message>
    <message>
        <source>US dollar</source>
        <translation>Dólar estadounidense</translation>
    </message>
    <message>
        <source>Euro</source>
        <translation>Euro</translation>
    </message>
    <message>
        <source>Swiss franc</source>
        <translation>Franco suizo</translation>
    </message>
    <message>
        <source>Chinese yuan</source>
        <translation>Yuan chino</translation>
    </message>
    <message>
        <source>Russian ruble</source>
        <translation>Rublo ruso</translation>
    </message>
</context>
<context>
    <name>fm::DashboardPage</name>
    <message>
        <source>Overview</source>
        <translation>Resumen</translation>
    </message>
    <message>
        <source>Import new player data (FM export, HTML or CSV)</source>
        <translation>Importar nuevos datos de jugadores (exportación de FM, HTML o CSV)</translation>
    </message>
    <message>
        <source>No file selected…</source>
        <translation>Ningún archivo seleccionado…</translation>
    </message>
    <message>
        <source>Browse…</source>
        <translation>Examinar…</translation>
    </message>
    <message>
        <source>Import</source>
        <translation>Importar</translation>
    </message>
    <message>
        <source>File is a complete squad export of my club (detect departures)</source>
        <translation>El archivo es una exportación completa de la plantilla de mi club (detectar salidas)</translation>
    </message>
    <message>
        <source>Enable if the file contains ONLY players from your main and second team. The app detects players who have left the club and asks about them.</source>
        <translation>Actívalo si el archivo contiene SOLO jugadores de tu primer equipo y tu filial. La app detecta los jugadores que han dejado el club y te pregunta por ellos.</translation>
    </message>
    <message>
        <source>Automatically assign roles to new/unassigned players</source>
        <translation>Asignar roles automáticamente a jugadores nuevos o sin asignar</translation>
    </message>
    <message>
        <source>Choose save</source>
        <translation>Elegir partida</translation>
    </message>
    <message>
        <source>Saves (*.fm);;All files (*)</source>
        <translation>Partidas (*.fm);;Todos los archivos (*)</translation>
    </message>
    <message>
        <source>Squad Analysis</source>
        <translation>Análisis de la plantilla</translation>
    </message>
    <message>
        <source>My Club:</source>
        <translation>Mi club:</translation>
    </message>
    <message>
        <source>Analysis Tactic:</source>
        <translation>Táctica de análisis:</translation>
    </message>
    <message>
        <source>Players in core squad</source>
        <translation>Jugadores en la plantilla base</translation>
    </message>
    <message>
        <source>Total Squad Value</source>
        <translation>Valor total de la plantilla</translation>
    </message>
    <message>
        <source>Avg. Player Value</source>
        <translation>Valor medio por jugador</translation>
    </message>
    <message>
        <source>Avg. Age</source>
        <translation>Edad media</translation>
    </message>
    <message>
        <source>Positional Strength</source>
        <translation>Fuerza por posición</translation>
    </message>
    <message>
        <source>Combined</source>
        <translation>Combinado</translation>
    </message>
    <message>
        <source>In possession</source>
        <translation>Con posesión</translation>
    </message>
    <message>
        <source>Out of possession</source>
        <translation>Sin posesión</translation>
    </message>
    <message>
        <source>Both</source>
        <translation>Ambos</translation>
    </message>
    <message>
        <source>Colour by:</source>
        <translation>Colorear por:</translation>
    </message>
    <message>
        <source>Level</source>
        <translation>Nivel</translation>
    </message>
    <message>
        <source>Squad comparison</source>
        <translation>Comparación con la plantilla</translation>
    </message>
    <message>
        <source>Colour tiers as everywhere in the app: Poor to Legendary.</source>
        <translation>Niveles de color como en toda la app: de Pobre a Legendario.</translation>
    </message>
    <message>
        <source>Each starter compared with the squad median (median of the starters shown): grey within 1.5 points, orange below, blue above, strong from 4 points.</source>
        <translation>Cada titular comparado con la mediana de la plantilla (mediana de los titulares mostrados): gris a menos de 1,5 puntos, naranja por debajo, azul por encima, fuerte a partir de 4 puntos.</translation>
    </message>
    <message>
        <source>Name</source>
        <translation>Nombre</translation>
    </message>
    <message>
        <source>Age</source>
        <translation>Edad</translation>
    </message>
    <message>
        <source>Position</source>
        <translation>Posición</translation>
    </message>
    <message>
        <source>Personality</source>
        <translation>Personalidad</translation>
    </message>
    <message>
        <source>Playing Time</source>
        <translation>Tiempo de juego</translation>
    </message>
    <message>
        <source>Avg. Rating</source>
        <translation>Calificación media</translation>
    </message>
    <message>
        <source>Market Value</source>
        <translation>Valor de mercado</translation>
    </message>
    <message>
        <source>Transfer targets</source>
        <translation>Objetivos de fichaje</translation>
    </message>
    <message>
        <source>Possible reinforcements from your scouting database, based on the roles of the selected tactic.</source>
        <translation>Posibles refuerzos de tu base de datos de ojeo, según los roles de la táctica seleccionada.</translation>
    </message>
    <message>
        <source>Max. Age:</source>
        <translation>Edad máx.:</translation>
    </message>
    <message>
        <source>Max. Market Value:</source>
        <translation>Valor de mercado máx.:</translation>
    </message>
    <message>
        <source>%1 years</source>
        <translation>%1 años</translation>
    </message>
    <message>
        <source>far below</source>
        <translation>muy por debajo</translation>
    </message>
    <message>
        <source>below</source>
        <translation>por debajo</translation>
    </message>
    <message>
        <source>squad median</source>
        <translation>mediana de la plantilla</translation>
    </message>
    <message>
        <source>above</source>
        <translation>por encima</translation>
    </message>
    <message>
        <source>far above</source>
        <translation>muy por encima</translation>
    </message>
    <message>
        <source>Squad median: %1</source>
        <translation>Mediana de la plantilla: %1</translation>
    </message>
    <message>
        <source>Read player data (save game)</source>
        <translation>Leer datos de jugadores (partida)</translation>
    </message>
    <message>
        <source>Tip: &lt;a href=&quot;follow&quot;&gt;follow your save live&lt;/a&gt;, it is read again after every save in the game.</source>
        <translation>Consejo: &lt;a href=&quot;follow&quot;&gt;sigue tu partida en directo&lt;/a&gt;, se vuelve a leer tras cada guardado en el juego.</translation>
    </message>
    <message>
        <source>Following “%1”: read again after every save in the game.</source>
        <translation>Siguiendo “%1”: se vuelve a leer tras cada guardado en el juego.</translation>
    </message>
    <message>
        <source>Please import player data and select your club above to see the squad analysis.</source>
        <translation>Importa datos de jugadores y selecciona tu club arriba para ver el análisis de la plantilla.</translation>
    </message>
    <message>
        <source>No squad could be built for the tactic &apos;%1&apos; — there are no suitable players in your club.</source>
        <translation>No se pudo formar una plantilla para la táctica &apos;%1&apos; — no hay jugadores adecuados en tu club.</translation>
    </message>
    <message>
        <source>IP %1 · OOP %2</source>
        <translation>CP %1 · SP %2</translation>
    </message>
    <message>
        <source>If %1 is unavailable:</source>
        <translation>Si %1 no está disponible:</translation>
    </message>
    <message>
        <source>gap</source>
        <translation>hueco</translation>
    </message>
    <message>
        <source>No squad player fills the gap; one place stays empty.</source>
        <translation>Ningún jugador de la plantilla cubre el hueco; un puesto queda vacío.</translation>
    </message>
    <message>
        <source>XI %1</source>
        <translation>XI %1</translation>
    </message>
    <message>
        <source>%1 comes on (%2).</source>
        <translation>Entra %1 (%2).</translation>
    </message>
    <message>
        <source>%1 moves: %2 → %3.</source>
        <translation>%1 se mueve: %2 → %3.</translation>
    </message>
    <message>
        <source>Starting XI %1 DWRS points (sum of all eleven).</source>
        <translation>Once inicial %1 puntos DWRS (suma de los once).</translation>
    </message>
    <message>
        <source>free</source>
        <translation>libre</translation>
    </message>
    <message>
        <source>The squad has no player for %1.</source>
        <translation>La plantilla no tiene jugador para %1.</translation>
    </message>
    <message>
        <source>IP: %1</source>
        <translation>CP: %1</translation>
    </message>
    <message>
        <source>%1 in possession is empty.</source>
        <translation>%1 con posesión está vacío.</translation>
    </message>
    <message>
        <source>%1 (in possession %2, out of possession %3)</source>
        <translation>%1 (con posesión %2, sin posesión %3)</translation>
    </message>
    <message>
        <source>OOP: %1</source>
        <translation>SP: %1</translation>
    </message>
    <message>
        <source>%1 out of possession is empty.</source>
        <translation>%1 sin posesión está vacío.</translation>
    </message>
    <message>
        <source>Large: the starter&apos;s DWRS in his role.</source>
        <translation>Grande: el DWRS del titular en su rol.</translation>
    </message>
    <message>
        <source>Large: the starter&apos;s value over both line-ups (%1 % in possession).</source>
        <translation>Grande: el valor del titular en ambas alineaciones (%1 % con posesión).</translation>
    </message>
    <message>
        <source>Small: how the starting XI changes if he is out. The tooltip shows the details.</source>
        <translation>Pequeño: cómo cambia el once inicial si él falta. La información emergente muestra los detalles.</translation>
    </message>
    <message>
        <source>“XI −4.0”: if the player is out, the best cover comes on (as in Best XI under “Squad depth: a starter is missing”), and the sum of DWRS of the whole starting XI drops by 4.0. “gap”: no squad player fills the place. Based on the whole club without long-term injured and without players marked as not registered, otherwise without competition rules; manual places from Best XI apply.</source>
        <translation>“XI −4.0”: si el jugador falta, entra la mejor cobertura (como en el Mejor XI en “Fondo de armario: falta un titular”) y la suma de DWRS de todo el once inicial baja 4,0. “hueco”: ningún jugador de la plantilla cubre el puesto. Basado en todo el club sin lesionados de larga duración ni jugadores marcados como no inscritos, por lo demás sin reglas de competición; se aplican los puestos manuales del Mejor XI.</translation>
    </message>
    <message>
        <source>In-game date · season %1</source>
        <translation>Fecha del juego · temporada %1</translation>
    </message>
    <message>
        <source>State of the most recently read FM27 save</source>
        <translation>Estado de la última partida FM27 leída</translation>
    </message>
    <message>
        <source>Players at %1 (%2)</source>
        <translation>Jugadores en %1 (%2)</translation>
    </message>
    <message>
        <source>Your squad is well set up. No clear reinforcements found within the filter criteria.</source>
        <translation>Tu plantilla está bien montada. No se encontraron refuerzos claros dentro de los criterios del filtro.</translation>
    </message>
    <message>
        <source>Upgrade for %1</source>
        <translation>Mejora para %1</translation>
    </message>
    <message>
        <source>Rating</source>
        <translation>Calificación</translation>
    </message>
    <message>
        <source>%1 % (your best %2 %)</source>
        <translation>%1 % (tu mejor %2 %)</translation>
    </message>
    <message>
        <source>Value</source>
        <translation>Valor</translation>
    </message>
    <message>
        <source>Club: %1&lt;br/&gt;Positions: %2</source>
        <translation>Club: %1&lt;br/&gt;Posiciones: %2</translation>
    </message>
    <message>
        <source>Click for actions: profile, shortlist, comparison</source>
        <translation>Haz clic para acciones: perfil, preselección, comparación</translation>
    </message>
    <message>
        <source>%1 (%2%)</source>
        <translation>%1 (%2%)</translation>
    </message>
    <message>
        <source>Compare with %1</source>
        <translation>Comparar con %1</translation>
    </message>
    <message numerus="yes">
        <source>Compare with all %n</source>
        <translation>
            <numerusform>Comparar con %n jugador</numerusform>
            <numerusform>Comparar con los %n</numerusform>
        </translation>
    </message>
    <message>
        <source>Saves (*.fm);;Player lists (*.csv *.html *.htm);;All files (*)</source>
        <translation>Partidas (*.fm);;Listas de jugadores (*.csv *.html *.htm);;Todos los archivos (*)</translation>
    </message>
    <message>
        <source>Choose an FM export or FM27 save</source>
        <translation>Elige una exportación de FM o una partida FM27</translation>
    </message>
    <message>
        <source>FM exports and FM27 saves (*.html *.htm *.csv *.fm);;All files (*)</source>
        <translation>Exportaciones de FM y partidas FM27 (*.html *.htm *.csv *.fm);;Todos los archivos (*)</translation>
    </message>
    <message>
        <source>Import failed</source>
        <translation>Error en la importación</translation>
    </message>
    <message>
        <source>The file could not be imported.

%1

Possible causes: no &apos;UID&apos; column, or not a valid Football Manager export (HTML or CSV).</source>
        <translation>No se pudo importar el archivo.

%1

Posibles causas: no hay columna &apos;UID&apos; o no es una exportación válida de Football Manager (HTML o CSV).</translation>
    </message>
    <message>
        <source>Import complete</source>
        <translation>Importación completada</translation>
    </message>
    <message>
        <source>Tip: reading the save (.fm) directly is faster and needs no export.</source>
        <translation>Consejo: leer la partida (.fm) directamente es más rápido y no necesita exportación.</translation>
    </message>
    <message>
        <source>Show again next time</source>
        <translation>Volver a mostrar la próxima vez</translation>
    </message>
    <message>
        <source>Departures</source>
        <translation>Salidas</translation>
    </message>
    <message>
        <source>%1 player records updated.</source>
        <translation>%1 registros de jugadores actualizados.</translation>
    </message>
</context>
<context>
    <name>fm::Definitions</name>
    <message>
        <source>IP</source>
        <translation>CP</translation>
    </message>
    <message>
        <source>OOP</source>
        <translation>SP</translation>
    </message>
</context>
<context>
    <name>fm::DropZone</name>
    <message>
        <source>Drop an export here</source>
        <translation>Suelta aquí una exportación</translation>
    </message>
    <message>
        <source>CSV or HTML from Football Manager – or click to choose a file</source>
        <translation>CSV o HTML de Football Manager – o haz clic para elegir un archivo</translation>
    </message>
    <message>
        <source>Click to choose another file</source>
        <translation>Haz clic para elegir otro archivo</translation>
    </message>
    <message>
        <source>Choose an FM export or FM27 save</source>
        <translation>Elige una exportación de FM o una partida FM27</translation>
    </message>
    <message>
        <source>FM exports and FM27 saves (*.html *.htm *.csv *.fm);;All files (*)</source>
        <translation>Exportaciones de FM y partidas FM27 (*.html *.htm *.csv *.fm);;Todos los archivos (*)</translation>
    </message>
</context>
<context>
    <name>fm::DwrsColorSchemeEditor</name>
    <message>
        <source>Outfield players</source>
        <translation>Jugadores de campo</translation>
    </message>
    <message>
        <source>Goalkeepers</source>
        <translation>Porteros</translation>
    </message>
    <message>
        <source>Add band</source>
        <translation>Añadir franja</translation>
    </message>
    <message>
        <source>Remove top band</source>
        <translation>Quitar la franja superior</translation>
    </message>
    <message>
        <source>Soft transition</source>
        <translation>Transición suave</translation>
    </message>
    <message>
        <source> points</source>
        <translation> puntos</translation>
    </message>
    <message>
        <source>off (hard borders)</source>
        <translation>desactivada (bordes duros)</translation>
    </message>
    <message>
        <source>Custom</source>
        <translation>Personalizado</translation>
    </message>
    <message>
        <source>Colour</source>
        <translation>Color</translation>
    </message>
    <message>
        <source>Outfield from</source>
        <translation>Jugadores de campo desde</translation>
    </message>
    <message>
        <source>Goalkeepers from</source>
        <translation>Porteros desde</translation>
    </message>
    <message>
        <source>Band %1</source>
        <translation>Franja %1</translation>
    </message>
    <message>
        <source>Colour band %1</source>
        <translation>Color de la franja %1</translation>
    </message>
    <message>
        <source>no fill</source>
        <translation>sin relleno</translation>
    </message>
    <message>
        <source>Choose colour</source>
        <translation>Elegir color</translation>
    </message>
</context>
<context>
    <name>fm::DwrsProgressPage</name>
    <message>
        <source>DWRS Development</source>
        <translation>Evolución DWRS</translation>
    </message>
    <message>
        <source>How it is calculated</source>
        <translation>Cómo se calcula</translation>
    </message>
    <message>
        <source>Show or hide the explanation</source>
        <translation>Mostrar u ocultar la explicación</translation>
    </message>
    <message>
        <source>Who is improving, who stalls? Measured in uploads instead of calendar days.</source>
        <translation>¿Quién mejora y quién se estanca? Medido en cargas en lugar de días del calendario.</translation>
    </message>
    <message>
        <source>&lt;b&gt;Snapshots:&lt;/b&gt; Every upload is a snapshot. Uploads at most %1 minutes apart (e.g. squad, shortlist and full export of the same game week) count as one. The axis counts snapshots instead of days, because the export carries no in-game date.&lt;br&gt;&lt;b&gt;Δ:&lt;/b&gt; Change of the DWRS in percentage points over the chosen period, in the role of the &quot;Role&quot; column. The default is the role the player plays in the Best XI of your favorite tactic (Settings) — in the starting XI or the B-team. Anyone not there counts in his best role of that tactic. A new value is only stored when it changes by at least 1 point; in between the last value stays valid.&lt;br&gt;&lt;b&gt;Recalculations&lt;/b&gt; (changed weights, roles or formula) shift values without any real development. They appear as a dashed line and are factored out: earlier values are converted to today&apos;s calculation, Δ counts real change only. Recorded from version 1.4.14 on; older ones can no longer be detected. Newly visible attributes (scouted ranges turn into exact values after a signing) can cause a jump as well.</source>
        <translation>&lt;b&gt;Instantáneas:&lt;/b&gt; cada carga es una instantánea. Las cargas separadas como máximo %1 minutos (p. ej., plantilla, preselección y exportación completa de la misma semana de juego) cuentan como una. El eje cuenta instantáneas en lugar de días, porque la exportación no lleva fecha del juego.&lt;br&gt;&lt;b&gt;Δ:&lt;/b&gt; cambio del DWRS en puntos porcentuales durante el periodo elegido, en el rol de la columna &quot;Rol&quot;. Por defecto es el rol que el jugador ocupa en el Mejor XI de tu táctica favorita (Ajustes) — en el once inicial o en el equipo B. Quien no esté ahí cuenta en su mejor rol de esa táctica. Solo se guarda un valor nuevo cuando cambia al menos 1 punto; entre medias sigue valiendo el último valor.&lt;br&gt;&lt;b&gt;Recálculos&lt;/b&gt; (pesos, roles o fórmula cambiados) desplazan los valores sin una evolución real. Aparecen como línea discontinua y se descuentan: los valores anteriores se convierten al cálculo actual y Δ solo cuenta el cambio real. Registrados desde la versión 1.4.14; los anteriores ya no se pueden detectar. Los atributos que pasan a ser visibles (los rangos ojeados se convierten en valores exactos tras un fichaje) también pueden causar un salto.</translation>
    </message>
    <message>
        <source>Period:</source>
        <translation>Periodo:</translation>
    </message>
    <message>
        <source>Last %1</source>
        <translation>Últimas %1</translation>
    </message>
    <message>
        <source>Change over the last %1 snapshots (uploads)</source>
        <translation>Cambio en las últimas %1 instantáneas (cargas)</translation>
    </message>
    <message>
        <source>All</source>
        <translation>Todo</translation>
    </message>
    <message>
        <source>Change since the first snapshot</source>
        <translation>Cambio desde la primera instantánea</translation>
    </message>
    <message>
        <source>Player:</source>
        <translation>Jugador:</translation>
    </message>
    <message>
        <source>Youth</source>
        <translation>Jóvenes</translation>
    </message>
    <message>
        <source>Established</source>
        <translation>Consolidados</translation>
    </message>
    <message>
        <source>Role:</source>
        <translation>Rol:</translation>
    </message>
    <message>
        <source>The role that values and Δ refer to</source>
        <translation>El rol al que se refieren los valores y Δ</translation>
    </message>
    <message>
        <source>Search player…</source>
        <translation>Buscar jugador…</translation>
    </message>
    <message>
        <source>More roles</source>
        <translation>Más roles</translation>
    </message>
    <message>
        <source>Also show the player&apos;s %1 best roles</source>
        <translation>Mostrar también los %1 mejores roles del jugador</translation>
    </message>
    <message>
        <source>Back to the squad trend</source>
        <translation>Volver a la tendencia de la plantilla</translation>
    </message>
    <message>
        <source>Click a player to see his development in the table&apos;s role, Ctrl- or Shift-click compares several. Double-click opens the profile, right-click shows more actions.</source>
        <translation>Haz clic en un jugador para ver su evolución en el rol de la tabla; con Ctrl o Mayús + clic comparas varios. Doble clic abre el perfil, clic derecho muestra más acciones.</translation>
    </message>
    <message>
        <source>Role in the Best XI</source>
        <translation>Rol en el Mejor XI</translation>
    </message>
    <message>
        <source>Role in the Best XI (%1)</source>
        <translation>Rol en el Mejor XI (%1)</translation>
    </message>
    <message>
        <source>The role the player plays in the starting XI or B-team of the favorite tactic (Settings)</source>
        <translation>El rol que el jugador ocupa en el once inicial o en el equipo B de la táctica favorita (Ajustes)</translation>
    </message>
    <message>
        <source>Best role per player</source>
        <translation>Mejor rol por jugador</translation>
    </message>
    <message>
        <source>No national squad saved yet.</source>
        <translation>Todavía no hay una convocatoria guardada.</translation>
    </message>
    <message>
        <source>Please choose your club first (Overview or Settings).</source>
        <translation>Elige primero tu club (Resumen o Ajustes).</translation>
    </message>
    <message>
        <source>Up to %1 years, goalkeepers up to %2 (Settings → Squad and analysis)</source>
        <translation>Hasta %1 años, porteros hasta %2 (Ajustes → Plantilla y análisis)</translation>
    </message>
    <message>
        <source>Player</source>
        <translation>Jugador</translation>
    </message>
    <message>
        <source>Age</source>
        <translation>Edad</translation>
    </message>
    <message>
        <source>Δ last %1</source>
        <translation>Δ últimas %1</translation>
    </message>
    <message>
        <source>Δ total</source>
        <translation>Δ total</translation>
    </message>
    <message>
        <source>Trend</source>
        <translation>Tendencia</translation>
    </message>
    <message>
        <source>Current</source>
        <translation>Actual</translation>
    </message>
    <message>
        <source>Best XI</source>
        <translation>Mejor XI</translation>
    </message>
    <message>
        <source>Role</source>
        <translation>Rol</translation>
    </message>
    <message>
        <source>Change in percentage points over the chosen period</source>
        <translation>Cambio en puntos porcentuales durante el periodo elegido</translation>
    </message>
    <message>
        <source>Change since the player&apos;s first snapshot</source>
        <translation>Cambio desde la primera instantánea del jugador</translation>
    </message>
    <message>
        <source>Place in the Best XI of the favorite tactic (%1)</source>
        <translation>Puesto en el Mejor XI de la táctica favorita (%1)</translation>
    </message>
    <message>
        <source>Not in starting XI or B-team: best role of the tactic</source>
        <translation>No está en el once inicial ni en el equipo B: mejor rol de la táctica</translation>
    </message>
    <message>
        <source>Starting XI</source>
        <translation>Once inicial</translation>
    </message>
    <message>
        <source>B-Team</source>
        <translation>Equipo B</translation>
    </message>
    <message>
        <source>injured</source>
        <translation>lesionado</translation>
    </message>
    <message>
        <source>Long-term injured, missing from the Best XI: best role of the tactic</source>
        <translation>Lesionado de larga duración, ausente del Mejor XI: mejor rol de la táctica</translation>
    </message>
    <message>
        <source>No history in his Best XI role yet: values of his best role</source>
        <translation>Aún sin historial en su rol del Mejor XI: valores de su mejor rol</translation>
    </message>
    <message>
        <source>Trend over the chosen period</source>
        <translation>Tendencia en el periodo elegido</translation>
    </message>
    <message>
        <source>Ø change over the last %1 uploads</source>
        <translation>Ø cambio en las últimas %1 cargas</translation>
    </message>
    <message>
        <source>Ø change since the first snapshot</source>
        <translation>Ø cambio desde la primera instantánea</translation>
    </message>
    <message>
        <source>Snapshots · latest %1</source>
        <translation>Instantáneas · última %1</translation>
    </message>
    <message>
        <source>Snapshots</source>
        <translation>Instantáneas</translation>
    </message>
    <message>
        <source>Biggest jump</source>
        <translation>Mayor subida</translation>
    </message>
    <message>
        <source>Biggest drop</source>
        <translation>Mayor bajada</translation>
    </message>
    <message>
        <source>Biggest jump: %1</source>
        <translation>Mayor subida: %1</translation>
    </message>
    <message>
        <source>Biggest jump: nobody improved</source>
        <translation>Mayor subida: nadie mejoró</translation>
    </message>
    <message>
        <source>Biggest drop: %1</source>
        <translation>Mayor bajada: %1</translation>
    </message>
    <message>
        <source>Biggest drop: nobody declined</source>
        <translation>Mayor bajada: nadie empeoró</translation>
    </message>
    <message>
        <source>No DWRS history for these players yet.</source>
        <translation>Todavía no hay historial DWRS para estos jugadores.</translation>
    </message>
    <message>
        <source>No players for the current selection.</source>
        <translation>No hay jugadores para la selección actual.</translation>
    </message>
    <message>
        <source>Only one snapshot so far – after the next upload you will see the development here.</source>
        <translation>De momento solo hay una instantánea – tras la próxima carga verás aquí la evolución.</translation>
    </message>
    <message>
        <source>Ø all shown (%1)</source>
        <translation>Ø todos los mostrados (%1)</translation>
    </message>
    <message>
        <source>Ø youth (%1)</source>
        <translation>Ø jóvenes (%1)</translation>
    </message>
    <message>
        <source>Ø established (%1)</source>
        <translation>Ø consolidados (%1)</translation>
    </message>
    <message>
        <source>Squad trend: Ø change in percentage points</source>
        <translation>Tendencia de la plantilla: Ø cambio en puntos porcentuales</translation>
    </message>
    <message>
        <source>Player not found.</source>
        <translation>Jugador no encontrado.</translation>
    </message>
    <message>
        <source>%1 · best roles</source>
        <translation>%1 · mejores roles</translation>
    </message>
    <message>
        <source>Comparison as %1</source>
        <translation>Comparación como %1</translation>
    </message>
    <message>
        <source>Comparison in each player&apos;s Best XI role</source>
        <translation>Comparación en el rol del Mejor XI de cada jugador</translation>
    </message>
    <message>
        <source>Comparison, each in his best role</source>
        <translation>Comparación, cada uno en su mejor rol</translation>
    </message>
    <message>
        <source>No historical data for the current selection.</source>
        <translation>No hay datos históricos para la selección actual.</translation>
    </message>
</context>
<context>
    <name>fm::EditPlayerPage</name>
    <message>
        <source>Edit Player</source>
        <translation>Editar jugador</translation>
    </message>
    <message>
        <source>Players from my club</source>
        <translation>Jugadores de mi club</translation>
    </message>
    <message>
        <source>Markers for missing data: 🎯 primary role, 📄 playing time, 📍 natural positions</source>
        <translation>Marcas de datos que faltan: 🎯 rol principal, 📄 tiempo de juego, 📍 posiciones naturales</translation>
    </message>
    <message>
        <source>Or: search all players</source>
        <translation>O: buscar entre todos los jugadores</translation>
    </message>
    <message>
        <source>Search by name…</source>
        <translation>Buscar por nombre…</translation>
    </message>
    <message>
        <source>Management</source>
        <translation>Gestión</translation>
    </message>
    <message>
        <source>Club:</source>
        <translation>Club:</translation>
    </message>
    <message>
        <source>Playing Time (Agreed Playing Time):</source>
        <translation>Tiempo de juego (minutos acordados):</translation>
    </message>
    <message>
        <source>Registration</source>
        <translation>Inscripción</translation>
    </message>
    <message>
        <source>Home-grown (trained in the association)</source>
        <translation>Formado en el país (formado en la federación)</translation>
    </message>
    <message>
        <source>Registered with clubs of the association (e.g. England/Wales) for at least three seasons before turning 21.</source>
        <translation>Inscrito en clubes de la federación (p. ej., Inglaterra/Gales) durante al menos tres temporadas antes de cumplir 21.</translation>
    </message>
    <message>
        <source>Club-grown (trained at the club)</source>
        <translation>Formado en el club (formado en el club)</translation>
    </message>
    <message>
        <source>At least three seasons at the club itself between 15 and 21. Automatically counts as home-grown too.</source>
        <translation>Al menos tres temporadas en el propio club entre los 15 y los 21. Cuenta automáticamente también como formado en el país.</translation>
    </message>
    <message>
        <source>Non-EU player</source>
        <translation>Jugador extracomunitario</translation>
    </message>
    <message>
        <source>The game counts him as a non-EU player. Only shown when the chosen league limits non-EU players in the squad registration.</source>
        <translation>El juego lo cuenta como jugador extracomunitario. Solo se muestra cuando la liga elegida limita los extracomunitarios en la inscripción de la plantilla.</translation>
    </message>
    <message>
        <source>Minimum wage does not apply (e.g. loan)</source>
        <translation>No se aplica el salario mínimo (p. ej., cesión)</translation>
    </message>
    <message>
        <source>Can be registered in the game although the wage is below the minimum wage, e.g. a loan where your club pays only part of it. The wage budget still uses the wage from the export.</source>
        <translation>Puede inscribirse en el juego aunque el salario esté por debajo del mínimo, p. ej., una cesión en la que tu club solo paga una parte. El presupuesto salarial sigue usando el salario de la exportación.</translation>
    </message>
    <message>
        <source>U21 players need no place on the squad list. Automatic: up to 20 yes, from 22 no, at 21 unclear (counted as not U21 to be safe).</source>
        <translation>Los jugadores Sub-21 no necesitan plaza en la lista de inscritos. Automático: hasta 20 sí, desde 22 no, con 21 incierto (por seguridad cuenta como no Sub-21).</translation>
    </message>
    <message>
        <source>U21:</source>
        <translation>Sub-21:</translation>
    </message>
    <message>
        <source>LaLiga: EU players aged 18 or younger on 1 January of the season need no slot on the squad list. Automatic from age, in-game date, nationality and the non-EU mark; Yes/No decides by hand.</source>
        <translation>LaLiga: los jugadores de la UE con 18 años o menos el 1 de enero de la temporada no necesitan plaza en la lista de inscritos. Automático según edad, fecha del juego, nacionalidad y la marca de extracomunitario; Sí/No decide a mano.</translation>
    </message>
    <message>
        <source>U18 EU:</source>
        <translation>Sub-18 UE:</translation>
    </message>
    <message>
        <source>Tactical Profile</source>
        <translation>Perfil táctico</translation>
    </message>
    <message>
        <source>Natural Positions:</source>
        <translation>Posiciones naturales:</translation>
    </message>
    <message>
        <source>Set natural positions manually</source>
        <translation>Definir las posiciones naturales a mano</translation>
    </message>
    <message>
        <source>When unchecked, natural positions come from the save. Manual settings take priority and are kept during imports.</source>
        <translation>Si está desmarcado, las posiciones naturales vienen de la partida. Los ajustes manuales tienen prioridad y se mantienen en las importaciones.</translation>
    </message>
    <message>
        <source>The positions where this player is most effective (bonus in the squad calculation).</source>
        <translation>Las posiciones en las que este jugador rinde más (bonificación en el cálculo de la plantilla).</translation>
    </message>
    <message>
        <source>Primary Role:</source>
        <translation>Rol principal:</translation>
    </message>
    <message>
        <source>None</source>
        <translation>Ninguno</translation>
    </message>
    <message>
        <source>Left</source>
        <translation>Izquierda</translation>
    </message>
    <message>
        <source>Right</source>
        <translation>Derecha</translation>
    </message>
    <message>
        <source>Preferred central side for equally suitable assignments, including different roles. Applies in and out of possession. Preferred foot is not used for this.</source>
        <translation>Lado central preferido en asignaciones igual de adecuadas, también con roles distintos. Se aplica con posesión y sin posesión. La pierna buena no se usa para esto.</translation>
    </message>
    <message>
        <source>Preferred Side:</source>
        <translation>Lado preferido:</translation>
    </message>
    <message>
        <source>Save Changes</source>
        <translation>Guardar cambios</translation>
    </message>
    <message>
        <source>— Select player —</source>
        <translation>— Seleccionar jugador —</translation>
    </message>
    <message>
        <source>Editing: %1 (%2)</source>
        <translation>Editando: %1 (%2)</translation>
    </message>
    <message>
        <source>Automatic (yes)</source>
        <translation>Automático (sí)</translation>
    </message>
    <message>
        <source>Automatic (no)</source>
        <translation>Automático (no)</translation>
    </message>
    <message>
        <source>Automatic (unclear)</source>
        <translation>Automático (incierto)</translation>
    </message>
    <message>
        <source>Yes</source>
        <translation>Sí</translation>
    </message>
    <message>
        <source>No</source>
        <translation>No</translation>
    </message>
    <message>
        <source>Changes for %1 saved.</source>
        <translation>Cambios de %1 guardados.</translation>
    </message>
</context>
<context>
    <name>fm::FirstRunDialog</name>
    <message>
        <source>%1 — Initial setup</source>
        <translation>%1 — Configuración inicial</translation>
    </message>
    <message>
        <source>Welcome! Choose the folder where the Analyzer stores its data
(databases, settings, role definitions, backups).
You can change the folder later in the settings.</source>
        <translation>¡Bienvenido! Elige la carpeta en la que el analizador guarda sus datos
(bases de datos, ajustes, definiciones de roles, copias de seguridad).
Puedes cambiar la carpeta más tarde en los ajustes.</translation>
    </message>
    <message>
        <source>Browse…</source>
        <translation>Examinar…</translation>
    </message>
    <message>
        <source>Choose data folder</source>
        <translation>Elegir carpeta de datos</translation>
    </message>
    <message>
        <source>Check for new versions at startup</source>
        <translation>Buscar nuevas versiones al iniciar</translation>
    </message>
    <message>
        <source>Only asks GitHub for the latest version number. No data about you or your saves is sent, and nothing is installed automatically. Can be changed later under Settings → Saves.</source>
        <translation>Solo pide a GitHub el número de la última versión. No se envía ningún dato sobre ti ni tus partidas, y no se instala nada automáticamente. Se puede cambiar después en Ajustes → Partidas.</translation>
    </message>
    <message>
        <source>Get Started</source>
        <translation>Empezar</translation>
    </message>
    <message>
        <source>Quit</source>
        <translation>Salir</translation>
    </message>
</context>
<context>
    <name>fm::FootStrengthWidget</name>
    <message>
        <source>Very Weak</source>
        <translation>Muy débil</translation>
    </message>
    <message>
        <source>Weak</source>
        <translation>Débil</translation>
    </message>
    <message>
        <source>Reasonable</source>
        <translation>Decente</translation>
    </message>
    <message>
        <source>Fairly Strong</source>
        <translation>Bastante fuerte</translation>
    </message>
    <message>
        <source>Strong</source>
        <translation>Gran momento</translation>
    </message>
    <message>
        <source>Very Strong</source>
        <translation>Muy fuerte</translation>
    </message>
    <message>
        <source>Left Foot</source>
        <translation>Pierna izquierda</translation>
    </message>
    <message>
        <source>Right Foot</source>
        <translation>Pierna derecha</translation>
    </message>
</context>
<context>
    <name>fm::LineChartWidget</name>
    <message>
        <source>Uploads before the current state</source>
        <translation>Cargas antes del estado actual</translation>
    </message>
    <message>
        <source>No data</source>
        <translation>Sin datos</translation>
    </message>
    <message>
        <source>No historical DWRS data available yet.</source>
        <translation>Todavía no hay datos históricos de DWRS.</translation>
    </message>
    <message>
        <source>Recalculation</source>
        <translation>Recálculo</translation>
    </message>
    <message>
        <source>now</source>
        <translation>ahora</translation>
    </message>
    <message>
        <source>In-game date</source>
        <translation>Fecha del juego</translation>
    </message>
    <message>
        <source>Current state</source>
        <translation>Estado actual</translation>
    </message>
    <message>
        <source>Snapshot −%1</source>
        <translation>Instantánea −%1</translation>
    </message>
    <message>
        <source>Recalculation: factored out, earlier values are converted to the new calculation.</source>
        <translation>Recálculo: descontado, los valores anteriores se convierten al nuevo cálculo.</translation>
    </message>
</context>
<context>
    <name>fm::LiveSaveWatcher</name>
    <message>
        <source>Could not read save “%1”: %2</source>
        <translation>No se pudo leer la partida “%1”: %2</translation>
    </message>
    <message>
        <source>Read save “%1” (%2): %3 players updated.</source>
        <translation>Partida “%1” leída (%2): %3 jugadores actualizados.</translation>
    </message>
</context>
<context>
    <name>fm::MainWindow</name>
    <message>
        <source>Back (Alt+←)</source>
        <translation>Atrás (Alt+←)</translation>
    </message>
    <message>
        <source>Forward (Alt+→)</source>
        <translation>Adelante (Alt+→)</translation>
    </message>
    <message>
        <source>Home (Alt+Home)</source>
        <translation>Inicio (Alt+Inicio)</translation>
    </message>
    <message>
        <source>Players, pages, actions …    Ctrl+K</source>
        <translation>Jugadores, páginas, acciones …    Ctrl+K</translation>
    </message>
    <message>
        <source>Import</source>
        <translation>Importar</translation>
    </message>
    <message>
        <source>Later</source>
        <translation>Más tarde</translation>
    </message>
    <message>
        <source>Recalculation</source>
        <translation>Recálculo</translation>
    </message>
    <message>
        <source>DWRS recalculated: %1 ratings, %2 changed entries saved.</source>
        <translation>DWRS recalculado: %1 valoraciones, %2 entradas modificadas guardadas.</translation>
    </message>
    <message>
        <source>New FM27 rating profile</source>
        <translation>Nuevo perfil de valoración FM27</translation>
    </message>
    <message>
        <source>There is a new rating profile for FM27: “DWRS FM27 · harvestgreen22” (provisional).</source>
        <translation>Hay un nuevo perfil de valoración para FM27: “DWRS FM27 · harvestgreen22” (provisional).</translation>
    </message>
    <message>
        <source>It is based on measurements in FM27 matches and separates roles more clearly. Values have one decimal. Switching recalculates all ratings of this save; the history marks the switch. You can change the profile at any time under Settings → DWRS rating.</source>
        <translation>Se basa en mediciones en partidos de FM27 y separa los roles con más claridad. Los valores tienen un decimal. Cambiar recalcula todas las valoraciones de esta partida; el historial marca el cambio. Puedes cambiar el perfil cuando quieras en Ajustes → Valoración DWRS.</translation>
    </message>
    <message>
        <source>Use new profile</source>
        <translation>Usar el nuevo perfil</translation>
    </message>
    <message>
        <source>Keep previous</source>
        <translation>Mantener el anterior</translation>
    </message>
    <message>
        <source>Rating profile</source>
        <translation>Perfil de valoración</translation>
    </message>
    <message>
        <source>The DWRS calculation has been improved (goalkeepers are rated on all goalkeeping attributes). The ratings in this save still come from the old calculation.</source>
        <translation>Se ha mejorado el cálculo DWRS (los porteros se valoran con todos los atributos de portero). Las valoraciones de esta partida aún vienen del cálculo antiguo.</translation>
    </message>
    <message>
        <source>Recalculate now</source>
        <translation>Recalcular ahora</translation>
    </message>
    <message>
        <source>Switch save (Ctrl+O)</source>
        <translation>Cambiar de partida (Ctrl+O)</translation>
    </message>
    <message>
        <source>Club</source>
        <translation>Club</translation>
    </message>
    <message>
        <source>National Team</source>
        <translation>Selección nacional</translation>
    </message>
    <message>
        <source>Toggle day/night</source>
        <translation>Alternar día/noche</translation>
    </message>
    <message>
        <source>v%1 · ElectroHugin</source>
        <translation>v%1 · ElectroHugin</translation>
    </message>
    <message>
        <source>About %1</source>
        <translation>Acerca de %1</translation>
    </message>
    <message>
        <source>&amp;File</source>
        <translation>&amp;Archivo</translation>
    </message>
    <message>
        <source>New save …</source>
        <translation>Nueva partida …</translation>
    </message>
    <message>
        <source>Switch save …</source>
        <translation>Cambiar de partida …</translation>
    </message>
    <message>
        <source>Read player data (Ctrl+I). You can also simply drop a file onto the window.</source>
        <translation>Leer datos de jugadores (Ctrl+I). También puedes soltar un archivo en la ventana.</translation>
    </message>
    <message>
        <source>Import player data …</source>
        <translation>Leer datos de jugadores …</translation>
    </message>
    <message>
        <source>Quit</source>
        <translation>Salir</translation>
    </message>
    <message>
        <source>&amp;Language</source>
        <translation>&amp;Idioma</translation>
    </message>
    <message>
        <source>Currency</source>
        <translation>Moneda</translation>
    </message>
    <message>
        <source>Matching the language: %1</source>
        <translation>Según el idioma: %1</translation>
    </message>
    <message>
        <source>&amp;Help</source>
        <translation>A&amp;yuda</translation>
    </message>
    <message>
        <source>Welcome assistant …</source>
        <translation>Asistente de bienvenida …</translation>
    </message>
    <message>
        <source>What&apos;s new …</source>
        <translation>Novedades …</translation>
    </message>
    <message>
        <source>About %1…</source>
        <translation>Acerca de %1…</translation>
    </message>
    <message>
        <source>Language</source>
        <translation>Idioma</translation>
    </message>
    <message>
        <source>The language will change after a restart. Restart now?</source>
        <translation>El idioma cambiará tras reiniciar. ¿Reiniciar ahora?</translation>
    </message>
    <message>
        <source>Amounts are shown in the new currency after a restart. Restart now?</source>
        <translation>Los importes se mostrarán en la nueva moneda tras reiniciar. ¿Reiniciar ahora?</translation>
    </message>
    <message>
        <source>Recalculating DWRS ratings…</source>
        <translation>Recalculando valoraciones DWRS…</translation>
    </message>
    <message>
        <source>FM Dashboard</source>
        <translation>Panel de FM</translation>
    </message>
    <message>
        <source>Test version %1 is available.</source>
        <translation>La versión de prueba %1 está disponible.</translation>
    </message>
    <message>
        <source>Version %1 is available.</source>
        <translation>La versión %1 está disponible.</translation>
    </message>
    <message>
        <source>What&apos;s new</source>
        <translation>Novedades</translation>
    </message>
    <message>
        <source>Pages</source>
        <translation>Páginas</translation>
    </message>
    <message>
        <source>Actions</source>
        <translation>Acciones</translation>
    </message>
    <message>
        <source>Ctrl+I</source>
        <translation>Ctrl+I</translation>
    </message>
    <message>
        <source>Ctrl+O</source>
        <translation>Ctrl+O</translation>
    </message>
    <message>
        <source>Ctrl+N</source>
        <translation>Ctrl+N</translation>
    </message>
    <message>
        <source>Recalculate DWRS</source>
        <translation>Recalcular DWRS</translation>
    </message>
    <message>
        <source>Players</source>
        <translation>Jugadores</translation>
    </message>
    <message>
        <source>%1 players</source>
        <translation>%1 jugadores</translation>
    </message>
    <message>
        <source>Recently used</source>
        <translation>Usadas recientemente</translation>
    </message>
    <message>
        <source>Open save</source>
        <translation>Abrir partida</translation>
    </message>
    <message>
        <source>All saves …</source>
        <translation>Todas las partidas …</translation>
    </message>
    <message>
        <source>Choose save</source>
        <translation>Elegir partida</translation>
    </message>
    <message>
        <source>Saves (*.fm);;Player lists (*.csv *.html *.htm);;All files (*)</source>
        <translation>Partidas (*.fm);;Listas de jugadores (*.csv *.html *.htm);;Todos los archivos (*)</translation>
    </message>
    <message>
        <source>Choose an FM export or FM27 save</source>
        <translation>Elige una exportación de FM o una partida de FM27</translation>
    </message>
    <message>
        <source>FM exports and FM27 saves (*.html *.htm *.csv *.fm);;All files (*)</source>
        <translation>Exportaciones de FM y partidas de FM27 (*.html *.htm *.csv *.fm);;Todos los archivos (*)</translation>
    </message>
</context>
<context>
    <name>fm::MigrationWizard</name>
    <message>
        <source>Import Legacy Database</source>
        <translation>Importar base de datos antigua</translation>
    </message>
    <message>
        <source>Imports a database from the old Streamlit version into the new format.
The original file is not modified.</source>
        <translation>Importa una base de datos de la antigua versión Streamlit al nuevo formato.
El archivo original no se modifica.</translation>
    </message>
    <message>
        <source>Path to the old .db file…</source>
        <translation>Ruta al archivo .db antiguo…</translation>
    </message>
    <message>
        <source>Browse…</source>
        <translation>Examinar…</translation>
    </message>
    <message>
        <source>Legacy Database:</source>
        <translation>Base de datos antigua:</translation>
    </message>
    <message>
        <source>Name of the new database (without .db)</source>
        <translation>Nombre de la nueva base de datos (sin .db)</translation>
    </message>
    <message>
        <source>Target Name:</source>
        <translation>Nombre de destino:</translation>
    </message>
    <message>
        <source>Import config.ini, definitions.json, logo and flag from the legacy folder</source>
        <translation>Importar config.ini, definitions.json, logotipo y bandera de la carpeta antigua</translation>
    </message>
    <message>
        <source>Start Import</source>
        <translation>Iniciar importación</translation>
    </message>
    <message>
        <source>Close</source>
        <translation>Cerrar</translation>
    </message>
    <message>
        <source>Choose legacy database</source>
        <translation>Elegir base de datos antigua</translation>
    </message>
    <message>
        <source>SQLite databases (*.db);;All files (*)</source>
        <translation>Bases de datos SQLite (*.db);;Todos los archivos (*)</translation>
    </message>
    <message>
        <source>Please choose an existing .db file.</source>
        <translation>Elige un archivo .db existente.</translation>
    </message>
    <message>
        <source>Please provide a target name.</source>
        <translation>Indica un nombre de destino.</translation>
    </message>
    <message>
        <source>The database &apos;%1&apos; already exists. Overwrite?</source>
        <translation>La base de datos &apos;%1&apos; ya existe. ¿Sobrescribirla?</translation>
    </message>
    <message>
        <source>Importing %1 …</source>
        <translation>Importando %1 …</translation>
    </message>
    <message>
        <source>ERROR: %1</source>
        <translation>ERROR: %1</translation>
    </message>
    <message>
        <source>Done: %1 players, %2 rating entries imported (%3 orphaned skipped).</source>
        <translation>Hecho: %1 jugadores y %2 entradas de valoración importados (%3 huérfanas omitidas).</translation>
    </message>
    <message>
        <source>National squad: %1, shortlist: %2 players.</source>
        <translation>Selección nacional: %1, preselección: %2 jugadores.</translation>
    </message>
    <message>
        <source>Imported: %1</source>
        <translation>Importado: %1</translation>
    </message>
    <message>
        <source>WARNING: The definitions could not be loaded after the import (%1). The previous definitions remain active.</source>
        <translation>AVISO: No se pudieron cargar las definiciones tras la importación (%1). Siguen activas las definiciones anteriores.</translation>
    </message>
    <message>
        <source>Import complete. The database &apos;%1&apos; can now be selected.</source>
        <translation>Importación completada. Ya puedes seleccionar la base de datos &apos;%1&apos;.</translation>
    </message>
</context>
<context>
    <name>fm::NationalBestXiPage</name>
    <message>
        <source>National Best XI</source>
        <translation>Mejor XI de la selección</translation>
    </message>
    <message>
        <source>Tactic:</source>
        <translation>Táctica:</translation>
    </message>
    <message>
        <source>The playing time weighting (Agreed Playing Time) is left out here — it belongs to the club and must not distort the national team selection.</source>
        <translation>Aquí no se tiene en cuenta la ponderación por tiempo de juego (minutos acordados): pertenece al club y no debe distorsionar la selección nacional.</translation>
    </message>
    <message>
        <source>Starting XI</source>
        <translation>Once inicial</translation>
    </message>
    <message>
        <source>B-Team</source>
        <translation>Equipo B</translation>
    </message>
    <message>
        <source>Additional squad depth</source>
        <translation>Profundidad de plantilla adicional</translation>
    </message>
    <message>
        <source>Role</source>
        <translation>Rol</translation>
    </message>
    <message>
        <source>Name</source>
        <translation>Nombre</translation>
    </message>
    <message>
        <source>Age</source>
        <translation>Edad</translation>
    </message>
    <message>
        <source>DWRS</source>
        <translation>DWRS</translation>
    </message>
    <message>
        <source>No players in the national squad yet. Put it together under Squad → Selection.</source>
        <translation>Todavía no hay jugadores en la convocatoria de la selección. Configúrala en Plantilla → Selección.</translation>
    </message>
    <message>
        <source>No further players in the squad suitable as depth options for this tactic.</source>
        <translation>No hay más jugadores en la convocatoria aptos como alternativa para esta táctica.</translation>
    </message>
</context>
<context>
    <name>fm::NationalCallupPage</name>
    <message>
        <source>Call-up Assistant</source>
        <translation>Asistente de convocatoria</translation>
    </message>
    <message>
        <source>1. Current squad</source>
        <translation>1. Convocatoria actual</translation>
    </message>
    <message>
        <source>Use saved national squad</source>
        <translation>Usar la convocatoria guardada</translation>
    </message>
    <message>
        <source>Upload squad from FM export (HTML or CSV)</source>
        <translation>Cargar la convocatoria desde una exportación de FM (HTML o CSV)</translation>
    </message>
    <message>
        <source>Choose squad file…</source>
        <translation>Elegir archivo de convocatoria…</translation>
    </message>
    <message>
        <source>2. Parameters</source>
        <translation>2. Parámetros</translation>
    </message>
    <message>
        <source>Total squad size:</source>
        <translation>Tamaño total de la convocatoria:</translation>
    </message>
    <message>
        <source>of which goalkeepers:</source>
        <translation>de ellos porteros:</translation>
    </message>
    <message>
        <source>Tactic:</source>
        <translation>Táctica:</translation>
    </message>
    <message>
        <source>3. Injured / unavailable (for this run)</source>
        <translation>3. Lesionados / no disponibles (para esta ejecución)</translation>
    </message>
    <message>
        <source>Search pool by name…</source>
        <translation>Buscar en el grupo por nombre…</translation>
    </message>
    <message>
        <source>%1 players marked as unavailable.</source>
        <translation>%1 jugadores marcados como no disponibles.</translation>
    </message>
    <message>
        <source>Compute call-up</source>
        <translation>Calcular convocatoria</translation>
    </message>
    <message>
        <source>✅ Call up</source>
        <translation>✅ Convocar</translation>
    </message>
    <message>
        <source>❌ Drop</source>
        <translation>❌ Descartar</translation>
    </message>
    <message>
        <source>Apply recommended squad</source>
        <translation>Aplicar convocatoria recomendada</translation>
    </message>
    <message>
        <source>Copy name</source>
        <translation>Copiar nombre</translation>
    </message>
    <message>
        <source>Open profile</source>
        <translation>Abrir perfil</translation>
    </message>
    <message>
        <source>⚠️ Please fully configure your national team first under Settings → National team (name, country code, age limit).</source>
        <translation>⚠️ Configura primero por completo tu selección nacional en Ajustes → Selección nacional (nombre, código de país, límite de edad).</translation>
    </message>
    <message>
        <source>Pool: players with nationality &apos;%1&apos;%2. The assistant builds the strongest possible squad from the whole eligible pool and compares it with your current squad.</source>
        <translation>Grupo: jugadores con nacionalidad &apos;%1&apos;%2. El asistente forma la convocatoria más fuerte posible con todo el grupo elegible y la compara con tu convocatoria actual.</translation>
    </message>
    <message>
        <source> up to age %1</source>
        <translation> hasta %1 años</translation>
    </message>
    <message>
        <source>Uploaded squad: %1 players.</source>
        <translation>Convocatoria cargada: %1 jugadores.</translation>
    </message>
    <message>
        <source>No squad file loaded yet.</source>
        <translation>Todavía no se ha cargado ningún archivo de convocatoria.</translation>
    </message>
    <message>
        <source>Saved national squad: %1 players.</source>
        <translation>Convocatoria guardada: %1 jugadores.</translation>
    </message>
    <message>
        <source>Choose national-squad export</source>
        <translation>Elegir exportación de la convocatoria</translation>
    </message>
    <message>
        <source>FM exports (*.html *.htm *.csv);;All files (*)</source>
        <translation>Exportaciones de FM (*.html *.htm *.csv);;Todos los archivos (*)</translation>
    </message>
    <message>
        <source>Call-up</source>
        <translation>Convocatoria</translation>
    </message>
    <message>
        <source>Squad file could not be read: %1</source>
        <translation>No se pudo leer el archivo de convocatoria: %1</translation>
    </message>
    <message>
        <source>The file contains neither a &apos;%1&apos; nor a &apos;%2&apos; column.</source>
        <translation>El archivo no contiene ninguna columna &apos;%1&apos; ni &apos;%2&apos;.</translation>
    </message>
    <message>
        <source>No player from the file could be matched to the database. Does the export include a UID column?</source>
        <translation>Ningún jugador del archivo coincide con la base de datos. ¿Incluye la exportación una columna UID?</translation>
    </message>
    <message>
        <source>%1 players from the file taken as the current squad.</source>
        <translation>%1 jugadores del archivo tomados como convocatoria actual.</translation>
    </message>
    <message>
        <source>%1 not matched: %2</source>
        <translation>%1 sin coincidencia: %2</translation>
    </message>
    <message>
        <source>No tactic selected.</source>
        <translation>No hay ninguna táctica seleccionada.</translation>
    </message>
    <message>
        <source>Please upload a squad file first or switch to the saved squad.</source>
        <translation>Carga primero un archivo de convocatoria o cambia a la convocatoria guardada.</translation>
    </message>
    <message>
        <source>The number of goalkeepers must be smaller than the squad size.</source>
        <translation>El número de porteros debe ser menor que el tamaño de la convocatoria.</translation>
    </message>
    <message>
        <source>No eligible, available player in the pool. Check nationality/age limit and the injured markings.</source>
        <translation>No hay ningún jugador elegible y disponible en el grupo. Revisa la nacionalidad, el límite de edad y las marcas de lesionados.</translation>
    </message>
    <message>
        <source>(only %1 goalkeepers available in the pool)</source>
        <translation>(solo hay %1 porteros disponibles en el grupo)</translation>
    </message>
    <message>
        <source>&lt;b&gt;Recommended squad:&lt;/b&gt; %1 players (%2 goalkeepers%3) — tactic %4.&lt;br&gt;&lt;b&gt;%5&lt;/b&gt; to call up, &lt;b&gt;%6&lt;/b&gt; to drop.</source>
        <translation>&lt;b&gt;Convocatoria recomendada:&lt;/b&gt; %1 jugadores (%2 porteros%3) — táctica %4.&lt;br&gt;&lt;b&gt;%5&lt;/b&gt; por convocar, &lt;b&gt;%6&lt;/b&gt; por descartar.</translation>
    </message>
    <message>
        <source>Starting XI</source>
        <translation>Once inicial</translation>
    </message>
    <message>
        <source>B-Team</source>
        <translation>Equipo B</translation>
    </message>
    <message>
        <source>Squad depth</source>
        <translation>Profundidad de plantilla</translation>
    </message>
    <message>
        <source>%1  ·  %2  ·  DWRS %3%</source>
        <translation>%1  ·  %2  ·  DWRS %3%</translation>
    </message>
    <message>
        <source>None — the current squad is already optimal.</source>
        <translation>Ninguno: la convocatoria actual ya es la óptima.</translation>
    </message>
    <message>
        <source>Retired</source>
        <translation>Retired</translation>
    </message>
    <message>
        <source>stale</source>
        <translation>desactualizado</translation>
    </message>
    <message>
        <source>injured/blocked</source>
        <translation>lesionado/bloqueado</translation>
    </message>
    <message>
        <source>unavailable/ineligible</source>
        <translation>no disponible/no elegible</translation>
    </message>
    <message>
        <source>surplus</source>
        <translation>sobrante</translation>
    </message>
    <message>
        <source>%1  ·  %2</source>
        <translation>%1  ·  %2</translation>
    </message>
    <message>
        <source>None — no current player needs to make way.</source>
        <translation>Ninguno: ningún jugador actual tiene que dejar su sitio.</translation>
    </message>
    <message>
        <source>Save the recommended squad (%1 players) as the national squad? The previous national squad will be replaced.</source>
        <translation>¿Guardar la convocatoria recomendada (%1 jugadores) como convocatoria de la selección? Se reemplazará la convocatoria anterior.</translation>
    </message>
    <message>
        <source>%1 players saved in the national squad.</source>
        <translation>%1 jugadores guardados en la convocatoria de la selección.</translation>
    </message>
</context>
<context>
    <name>fm::NationalDashboardPage</name>
    <message>
        <source>National Team Overview</source>
        <translation>Resumen de la selección</translation>
    </message>
    <message>
        <source>⬆️ Import new player data (FM export, HTML or CSV)</source>
        <translation>⬆️ Importar nuevos datos de jugadores (exportación de FM, HTML o CSV)</translation>
    </message>
    <message>
        <source>No file selected…</source>
        <translation>Ningún archivo seleccionado…</translation>
    </message>
    <message>
        <source>Browse…</source>
        <translation>Examinar…</translation>
    </message>
    <message>
        <source>Import</source>
        <translation>Importar</translation>
    </message>
    <message>
        <source>Replace national squad with players from this file</source>
        <translation>Reemplazar la convocatoria de la selección con los jugadores de este archivo</translation>
    </message>
    <message>
        <source>When enabled, the current national squad is cleared and replaced with ALL players from this export file — handy for quick squad updates.</source>
        <translation>Si está activado, se vacía la convocatoria actual de la selección y se sustituye por TODOS los jugadores de este archivo de exportación; práctico para actualizar la convocatoria rápidamente.</translation>
    </message>
    <message>
        <source>Automatically assign roles to new/unassigned players</source>
        <translation>Asignar roles automáticamente a jugadores nuevos o sin asignar</translation>
    </message>
    <message>
        <source>Choose an FM export or FM27 save</source>
        <translation>Elige una exportación de FM o una partida de FM27</translation>
    </message>
    <message>
        <source>FM exports and FM27 saves (*.html *.htm *.csv *.fm);;All files (*)</source>
        <translation>Exportaciones de FM y partidas de FM27 (*.html *.htm *.csv *.fm);;Todos los archivos (*)</translation>
    </message>
    <message>
        <source>Squad Analysis</source>
        <translation>Análisis de la plantilla</translation>
    </message>
    <message>
        <source>Analysis Tactic:</source>
        <translation>Táctica de análisis:</translation>
    </message>
    <message>
        <source>Players in squad</source>
        <translation>Jugadores en la convocatoria</translation>
    </message>
    <message>
        <source>Avg. Age</source>
        <translation>Edad media</translation>
    </message>
    <message>
        <source>Positional Strength</source>
        <translation>Fuerza por posiciones</translation>
    </message>
    <message>
        <source>Name</source>
        <translation>Nombre</translation>
    </message>
    <message>
        <source>Age</source>
        <translation>Edad</translation>
    </message>
    <message>
        <source>Avg. Rating</source>
        <translation>Calificación media</translation>
    </message>
    <message>
        <source>Club</source>
        <translation>Club</translation>
    </message>
    <message>
        <source>Position</source>
        <translation>Posición</translation>
    </message>
    <message>
        <source>🎯 Possible call-ups</source>
        <translation>🎯 Posibles convocatorias</translation>
    </message>
    <message>
        <source>Possible reinforcements from the eligible player pool who are not currently in the squad.</source>
        <translation>Posibles refuerzos del grupo de jugadores elegibles que no están actualmente en la convocatoria.</translation>
    </message>
    <message>
        <source>Max. Age:</source>
        <translation>Edad máx.:</translation>
    </message>
    <message>
        <source>%1 years</source>
        <translation>%1 años</translation>
    </message>
    <message>
        <source>⚠️ Please fully configure your national team first under Settings → National team (name, country code, age limit).</source>
        <translation>⚠️ Configura primero por completo tu selección nacional en Ajustes → Selección nacional (nombre, código de país, límite de edad).</translation>
    </message>
    <message>
        <source>No players in the national squad yet. Put it together under Squad → Selection.</source>
        <translation>Todavía no hay jugadores en la convocatoria de la selección. Configúrala en Plantilla → Selección.</translation>
    </message>
    <message>
        <source>Current %1 squad</source>
        <translation>Convocatoria actual de %1</translation>
    </message>
    <message>
        <source>✅ Your squad is well set up! No clear reinforcements found in the eligible pool.</source>
        <translation>✅ ¡Tu convocatoria está bien montada! No se encontraron refuerzos claros en el grupo elegible.</translation>
    </message>
    <message>
        <source>Upgrade for &lt;b&gt;%1&lt;/b&gt;</source>
        <translation>Mejora para &lt;b&gt;%1&lt;/b&gt;</translation>
    </message>
    <message>
        <source>🎯 &lt;b&gt;Rating:&lt;/b&gt; %1 %% (your best: %2 %%)&lt;br/&gt;🎂 &lt;b&gt;Age:&lt;/b&gt; %3</source>
        <translation>🎯 &lt;b&gt;Valoración:&lt;/b&gt; %1 %% (tu mejor: %2 %%)&lt;br/&gt;🎂 &lt;b&gt;Edad:&lt;/b&gt; %3</translation>
    </message>
    <message>
        <source>Club: %1&lt;br/&gt;Positions: %2</source>
        <translation>Club: %1&lt;br/&gt;Posiciones: %2</translation>
    </message>
    <message>
        <source>Import failed</source>
        <translation>Error en la importación</translation>
    </message>
    <message>
        <source>❌ The file could not be imported.

%1</source>
        <translation>❌ No se pudo importar el archivo.

%1</translation>
    </message>
    <message>
        <source>National Squad</source>
        <translation>Convocatoria de la selección</translation>
    </message>
    <message>
        <source>🔁 National squad replaced with %1 players from the file.</source>
        <translation>🔁 Convocatoria de la selección reemplazada por %1 jugadores del archivo.</translation>
    </message>
    <message>
        <source>Import complete</source>
        <translation>Importación completada</translation>
    </message>
</context>
<context>
    <name>fm::NationalSquadMatrixPage</name>
    <message>
        <source>National Squad Matrix</source>
        <translation>Matriz de la selección</translation>
    </message>
    <message>
        <source>Tactic:</source>
        <translation>Táctica:</translation>
    </message>
    <message>
        <source>Extra details (foot, height)</source>
        <translation>Detalles adicionales (pierna, altura)</translation>
    </message>
    <message>
        <source>Hide retired/stale</source>
        <translation>Ocultar retirados/desactualizados</translation>
    </message>
    <message>
        <source>Hides players whose club is set to &apos;Retired&apos; or who were missing from the latest full exports (except your own club and the shortlist).</source>
        <translation>Oculta a los jugadores cuyo club es &apos;Retired&apos; o que faltaban en las últimas exportaciones completas (excepto tu propio club y la preselección).</translation>
    </message>
    <message>
        <source>Current Squad</source>
        <translation>Convocatoria actual</translation>
    </message>
    <message>
        <source>Eligible Pool (not called up)</source>
        <translation>Grupo elegible (no convocados)</translation>
    </message>
    <message>
        <source>Search by name…</source>
        <translation>Buscar por nombre…</translation>
    </message>
    <message>
        <source>Name</source>
        <translation>Nombre</translation>
    </message>
    <message>
        <source>Age</source>
        <translation>Edad</translation>
    </message>
    <message>
        <source>Position</source>
        <translation>Posición</translation>
    </message>
    <message>
        <source>Personality</source>
        <translation>Personalidad</translation>
    </message>
    <message>
        <source>Club</source>
        <translation>Club</translation>
    </message>
    <message>
        <source>Left Foot</source>
        <translation>Pierna izquierda</translation>
    </message>
    <message>
        <source>Right Foot</source>
        <translation>Pierna derecha</translation>
    </message>
    <message>
        <source>Height</source>
        <translation>Altura</translation>
    </message>
    <message>
        <source>All Roles</source>
        <translation>Todos los roles</translation>
    </message>
    <message>
        <source>Current Squad (%1)</source>
        <translation>Convocatoria actual (%1)</translation>
    </message>
    <message>
        <source>Eligible Pool — not called up (%1)</source>
        <translation>Grupo elegible: no convocados (%1)</translation>
    </message>
</context>
<context>
    <name>fm::NationalSquadSelectionPage</name>
    <message>
        <source>National Squad Selection</source>
        <translation>Selección de la convocatoria</translation>
    </message>
    <message>
        <source>Available Player Pool</source>
        <translation>Grupo de jugadores disponibles</translation>
    </message>
    <message>
        <source>Search available players by name…</source>
        <translation>Buscar jugadores disponibles por nombre…</translation>
    </message>
    <message>
        <source>Add →</source>
        <translation>Añadir →</translation>
    </message>
    <message>
        <source>← Remove</source>
        <translation>← Quitar</translation>
    </message>
    <message>
        <source>Save National Squad</source>
        <translation>Guardar convocatoria de la selección</translation>
    </message>
    <message>
        <source>⚠️ Please fully configure your national team first under Settings → National team (name, country code, age limit).</source>
        <translation>⚠️ Configura primero por completo tu selección nacional en Ajustes → Selección nacional (nombre, código de país, límite de edad).</translation>
    </message>
    <message>
        <source>Pool: players with nationality &apos;%1&apos;%2. Double-click or use the buttons to move them; saving stores the selection in the database.</source>
        <translation>Grupo: jugadores con nacionalidad &apos;%1&apos;%2. Haz doble clic o usa los botones para moverlos; al guardar, la selección se almacena en la base de datos.</translation>
    </message>
    <message>
        <source> up to age %1</source>
        <translation> hasta %1 años</translation>
    </message>
    <message>
        <source>Current Squad (%1 players)%2</source>
        <translation>Convocatoria actual (%1 jugadores)%2</translation>
    </message>
    <message>
        <source> — unsaved</source>
        <translation> — sin guardar</translation>
    </message>
    <message>
        <source>National Squad</source>
        <translation>Convocatoria de la selección</translation>
    </message>
    <message>
        <source>%1 players saved in the national squad.</source>
        <translation>%1 jugadores guardados en la convocatoria de la selección.</translation>
    </message>
</context>
<context>
    <name>fm::NewRolePage</name>
    <message>
        <source>Create New Role</source>
        <translation>Crear nuevo rol</translation>
    </message>
    <message>
        <source>Define a new outfield role. The abbreviation is generated automatically as you type. Once created, the role is available everywhere in the app.</source>
        <translation>Define un nuevo rol de jugador de campo. La abreviatura se genera automáticamente mientras escribes. Una vez creado, el rol está disponible en toda la app.</translation>
    </message>
    <message>
        <source>1. Basic data</source>
        <translation>1. Datos básicos</translation>
    </message>
    <message>
        <source>Full role name:</source>
        <translation>Nombre completo del rol:</translation>
    </message>
    <message>
        <source>e.g. &apos;Advanced Playmaker&apos;</source>
        <translation>p. ej., &apos;Organizador adelantado&apos;</translation>
    </message>
    <message>
        <source>Category:</source>
        <translation>Categoría:</translation>
    </message>
    <message>
        <source>Defence</source>
        <translation>Defensa</translation>
    </message>
    <message>
        <source>Midfield</source>
        <translation>Mediocampo</translation>
    </message>
    <message>
        <source>Attack</source>
        <translation>Ataque</translation>
    </message>
    <message>
        <source>Duty:</source>
        <translation>Tarea:</translation>
    </message>
    <message>
        <source>2. Position assignment</source>
        <translation>2. Asignación de posiciones</translation>
    </message>
    <message>
        <source>Check the positions where this role can be used.</source>
        <translation>Marca las posiciones en las que se puede usar este rol.</translation>
    </message>
    <message>
        <source>3. Key and preferred attributes</source>
        <translation>3. Atributos clave y preferidos</translation>
    </message>
    <message>
        <source>&apos;Key&apos; (K) gets the highest multiplier, &apos;Preferred&apos; (P) a medium one. If both are checked, &apos;Key&apos; wins.</source>
        <translation>&apos;Clave&apos; (K) recibe el multiplicador más alto, &apos;Preferido&apos; (P) uno medio. Si ambos están marcados, prevalece &apos;Clave&apos;.</translation>
    </message>
    <message>
        <source>Technical</source>
        <translation>Técnica</translation>
    </message>
    <message>
        <source>Mental</source>
        <translation>Mental</translation>
    </message>
    <message>
        <source>Physical</source>
        <translation>Físico</translation>
    </message>
    <message>
        <source>&lt;b&gt;Generated abbreviation:&lt;/b&gt; &lt;code&gt;%1&lt;/code&gt; (serves as a unique ID)</source>
        <translation>&lt;b&gt;Abreviatura generada:&lt;/b&gt; &lt;code&gt;%1&lt;/code&gt; (sirve como ID única)</translation>
    </message>
    <message>
        <source>New Role</source>
        <translation>Nuevo rol</translation>
    </message>
    <message>
        <source>Please enter a role name and select at least one position.</source>
        <translation>Introduce un nombre de rol y elige al menos una posición.</translation>
    </message>
    <message>
        <source>The abbreviation &apos;%1&apos; already exists. Please choose a different role name or duty.</source>
        <translation>La abreviatura &apos;%1&apos; ya existe. Elige otro nombre de rol u otra tarea.</translation>
    </message>
    <message>
        <source>The role was saved, but the definitions could not be reloaded: %1</source>
        <translation>El rol se guardó, pero no se pudieron recargar las definiciones: %1</translation>
    </message>
    <message>
        <source>Role &apos;%1&apos; was created and is now available everywhere. Assign it to players under Roles &amp; Tactics → Assign Roles.</source>
        <translation>Se creó el rol &apos;%1&apos; y ya está disponible en todas partes. Asígnalo a jugadores en Roles y tácticas → Asignar roles.</translation>
    </message>
</context>
<context>
    <name>fm::NewSaveWizard</name>
    <message>
        <source>New save</source>
        <translation>Nueva partida</translation>
    </message>
    <message>
        <source>Save</source>
        <translation>Partida</translation>
    </message>
    <message>
        <source>First import</source>
        <translation>Primera importación</translation>
    </message>
    <message>
        <source>Cancel</source>
        <translation>Cancelar</translation>
    </message>
    <message>
        <source>Skip</source>
        <translation>Omitir</translation>
    </message>
    <message>
        <source>Next</source>
        <translation>Siguiente</translation>
    </message>
    <message>
        <source>Name</source>
        <translation>Nombre</translation>
    </message>
    <message>
        <source>e.g. My club 2027</source>
        <translation>p. ej., Mi club 2027</translation>
    </message>
    <message>
        <source>Just for you to recognise it, e.g. club and starting year.</source>
        <translation>Solo para que la reconozcas, p. ej., club y año de inicio.</translation>
    </message>
    <message>
        <source>Football Manager Version</source>
        <translation>Versión de Football Manager</translation>
    </message>
    <message>
        <source>Import: %1</source>
        <translation>Importación: %1</translation>
    </message>
    <message>
        <source>Why can’t the version be changed later?</source>
        <translation>¿Por qué no se puede cambiar la versión más tarde?</translation>
    </message>
    <message>
        <source>A save’s roles, ratings and history refer to the roles of its FM version. For another Football Manager you therefore create a separate save. Your existing saves stay unchanged.</source>
        <translation>Los roles, valoraciones e historial de una partida se refieren a los roles de su versión de FM. Para otro Football Manager creas, por tanto, una partida aparte. Tus partidas existentes no cambian.</translation>
    </message>
    <message>
        <source>Settings</source>
        <translation>Ajustes</translation>
    </message>
    <message>
        <source>Default settings</source>
        <translation>Ajustes predeterminados</translation>
    </message>
    <message>
        <source>Copy from “%1”</source>
        <translation>Copiar de “%1”</translation>
    </message>
    <message>
        <source>Copies weights, colors, analysis options, roles and tactics. Club, logo, players, favorites and the live-tracked FM27 save come from the new save itself.</source>
        <translation>Copia pesos, colores, opciones de análisis, roles y tácticas. El club, el escudo, los jugadores, las favoritas y la partida de FM27 seguida en directo vienen de la propia partida nueva.</translation>
    </message>
    <message>
        <source>Import</source>
        <translation>Importar</translation>
    </message>
    <message>
        <source>Follow save live</source>
        <translation>Seguir la partida en directo</translation>
    </message>
    <message>
        <source>While the analyzer is open, it reads the save again every time the game saves, autosaves included.</source>
        <translation>Mientras el analizador está abierto, vuelve a leer la partida cada vez que el juego guarda, autoguardados incluidos.</translation>
    </message>
    <message>
        <source>Automatically assign suitable roles to new players</source>
        <translation>Asignar automáticamente roles adecuados a los jugadores nuevos</translation>
    </message>
    <message>
        <source>Set up later</source>
        <translation>Configurar más tarde</translation>
    </message>
    <message>
        <source>Done</source>
        <translation>Hecho</translation>
    </message>
    <message>
        <source>Read save</source>
        <translation>Leer partida</translation>
    </message>
    <message>
        <source>Choose your save file from Football Manager. The analyzer reads it directly, quickly even for large databases.</source>
        <translation>Elige tu archivo de partida de Football Manager. El analizador lo lee directamente, rápido incluso con bases de datos grandes.</translation>
    </message>
    <message>
        <source>Drag your save here</source>
        <translation>Arrastra tu partida aquí</translation>
    </message>
    <message>
        <source>%1 save (.fm), or click to choose it</source>
        <translation>Partida de %1 (.fm), o haz clic para elegirla</translation>
    </message>
    <message>
        <source>Choose save</source>
        <translation>Elegir partida</translation>
    </message>
    <message>
        <source>Saves (*.fm);;Player lists (*.csv *.html *.htm);;All files (*)</source>
        <translation>Partidas (*.fm);;Listas de jugadores (*.csv *.html *.htm);;Todos los archivos (*)</translation>
    </message>
    <message>
        <source>Drop a player export from Football Manager here, for example your squad or a scouting list. You can import more exports at any time later.</source>
        <translation>Suelta aquí una exportación de jugadores de Football Manager, por ejemplo tu plantilla o una lista de ojeo. Puedes importar más exportaciones en cualquier momento.</translation>
    </message>
    <message>
        <source>The file could not be imported: %1</source>
        <translation>No se pudo importar el archivo: %1</translation>
    </message>
</context>
<context>
    <name>fm::NewTacticPage</name>
    <message>
        <source>Your tactics</source>
        <translation>Tus tácticas</translation>
    </message>
    <message>
        <source>Edit</source>
        <translation>Editar</translation>
    </message>
    <message>
        <source>Opens the tactic in the editor below.</source>
        <translation>Abre la táctica en el editor de abajo.</translation>
    </message>
    <message>
        <source>Rename…</source>
        <translation>Renombrar…</translation>
    </message>
    <message>
        <source>Favourites and saved bridges follow.</source>
        <translation>Las favoritas y los enlaces guardados se actualizan.</translation>
    </message>
    <message>
        <source>Duplicate…</source>
        <translation>Duplicar…</translation>
    </message>
    <message>
        <source>Creates a copy under a new name.</source>
        <translation>Crea una copia con un nombre nuevo.</translation>
    </message>
    <message>
        <source>Delete…</source>
        <translation>Eliminar…</translation>
    </message>
    <message>
        <source>Removes the tactic from this save. Bundled examples can be deleted too; updates do not bring them back.</source>
        <translation>Quita la táctica de esta partida. También se pueden eliminar los ejemplos incluidos; las actualizaciones no los vuelven a traer.</translation>
    </message>
    <message>
        <source>Export…</source>
        <translation>Exportar…</translation>
    </message>
    <message>
        <source>Saves the tactic as a file (.%1) for another save or other users, including the roles it uses.</source>
        <translation>Guarda la táctica como archivo (.%1) para otra partida u otros usuarios, incluidos los roles que usa.</translation>
    </message>
    <message>
        <source>Import…</source>
        <translation>Importar…</translation>
    </message>
    <message>
        <source>Reads a tactic file (.%1) into this save.</source>
        <translation>Carga un archivo de táctica (.%1) en esta partida.</translation>
    </message>
    <message>
        <source>Tactics belong to the open save. Edits, deletions and imports survive updates; an update at most adds new example tactics.</source>
        <translation>Las tácticas pertenecen a la partida abierta. Las ediciones, eliminaciones e importaciones sobreviven a las actualizaciones; una actualización como mucho añade nuevas tácticas de ejemplo.</translation>
    </message>
    <message>
        <source>1. Tactic name</source>
        <translation>1. Nombre de la táctica</translation>
    </message>
    <message>
        <source>Formation name:</source>
        <translation>Nombre de la formación:</translation>
    </message>
    <message>
        <source>e.g. &apos;My Gegenpress&apos;</source>
        <translation>p. ej., &apos;Mi Gegenpress&apos;</translation>
    </message>
    <message>
        <source>Formation:</source>
        <translation>Formación:</translation>
    </message>
    <message>
        <source>Cancel editing</source>
        <translation>Cancelar edición</translation>
    </message>
    <message>
        <source>Clears the editor for a new tactic; nothing is saved.</source>
        <translation>Vacía el editor para una táctica nueva; no se guarda nada.</translation>
    </message>
    <message>
        <source>Create New Tactic</source>
        <translation>Crear nueva táctica</translation>
    </message>
    <message>
        <source>Template from the game:</source>
        <translation>Plantilla del juego:</translation>
    </message>
    <message>
        <source>Fills the slots of this formation with the first matching role. You can change every role afterwards.</source>
        <translation>Rellena los puestos de esta formación con el primer rol adecuado. Después puedes cambiar cada rol.</translation>
    </message>
    <message>
        <source>Apply</source>
        <translation>Aplicar</translation>
    </message>
    <message>
        <source>Click a “+” to place a role there, or click a role to change it.</source>
        <translation>Haz clic en un “+” para colocar un rol ahí, o haz clic en un rol para cambiarlo.</translation>
    </message>
    <message>
        <source>✕ Clear place</source>
        <translation>✕ Vaciar puesto</translation>
    </message>
    <message>
        <source>— Unfilled —</source>
        <translation>— Sin ocupar —</translation>
    </message>
    <message>
        <source>A tactic has two line-ups: one in possession and one out of possession, each with a goalkeeper and ten outfield players. The places do not have to match; the analyzer distributes the players later by itself. Click a “+” to place a role there, or click a role to change it. A template from the game makes it quicker.</source>
        <translation>Una táctica tiene dos alineaciones: una con posesión y otra sin posesión, cada una con un portero y diez jugadores de campo. Los puestos no tienen que coincidir; el analizador reparte después a los jugadores por sí solo. Haz clic en un “+” para colocar un rol ahí, o haz clic en un rol para cambiarlo. Una plantilla del juego lo agiliza.</translation>
    </message>
    <message>
        <source>Build your formation on the pitch below: click a “+” to place a role there, or click a role to change it — exactly one goalkeeper and ten outfield players.</source>
        <translation>Monta tu formación en el campo de abajo: haz clic en un “+” para colocar un rol ahí, o haz clic en un rol para cambiarlo; exactamente un portero y diez jugadores de campo.</translation>
    </message>
    <message>
        <source>2b. Line-up out of possession</source>
        <translation>2b. Alineación sin posesión</translation>
    </message>
    <message>
        <source>2. Design formation</source>
        <translation>2. Diseñar la formación</translation>
    </message>
    <message>
        <source>2a. Line-up in possession</source>
        <translation>2a. Alineación con posesión</translation>
    </message>
    <message>
        <source>✅ 10 outfield players selected.</source>
        <translation>✅ 10 jugadores de campo seleccionados.</translation>
    </message>
    <message>
        <source>Outfield players selected: %1 / 10</source>
        <translation>Jugadores de campo seleccionados: %1 / 10</translation>
    </message>
    <message>
        <source>&lt;b&gt;Full tactic name:&lt;/b&gt; &lt;code&gt;%1&lt;/code&gt;</source>
        <translation>&lt;b&gt;Nombre completo de la táctica:&lt;/b&gt; &lt;code&gt;%1&lt;/code&gt;</translation>
    </message>
    <message>
        <source>in possession</source>
        <translation>con posesión</translation>
    </message>
    <message>
        <source>out of possession</source>
        <translation>sin posesión</translation>
    </message>
    <message>
        <source>New Tactic</source>
        <translation>Nueva táctica</translation>
    </message>
    <message>
        <source>The line-up %1 needs exactly 10 outfield players (currently: %2).</source>
        <translation>La alineación %1 necesita exactamente 10 jugadores de campo (ahora: %2).</translation>
    </message>
    <message>
        <source>You must select exactly 10 outfield players (currently: %1).</source>
        <translation>Debes seleccionar exactamente 10 jugadores de campo (ahora: %1).</translation>
    </message>
    <message>
        <source>Please choose a goalkeeper role %1.</source>
        <translation>Elige un rol de portero %1.</translation>
    </message>
    <message>
        <source>Please select a goalkeeper role.</source>
        <translation>Elige un rol de portero.</translation>
    </message>
    <message>
        <source>Save tactic</source>
        <translation>Guardar táctica</translation>
    </message>
    <message>
        <source>Please provide both a formation name and a formation (e.g. 4-2-3-1).</source>
        <translation>Indica un nombre de formación y una formación (p. ej., 4-2-3-1).</translation>
    </message>
    <message>
        <source>A tactic named &apos;%1&apos; already exists. Please choose a different name.</source>
        <translation>Ya existe una táctica llamada &apos;%1&apos;. Elige otro nombre.</translation>
    </message>
    <message>
        <source>Tactic &apos;%1&apos; has been saved.</source>
        <translation>Se guardó la táctica &apos;%1&apos;.</translation>
    </message>
    <message>
        <source>Tactic &apos;%1&apos; has been created and is now available everywhere.</source>
        <translation>Se creó la táctica &apos;%1&apos; y ya está disponible en todas partes.</translation>
    </message>
    <message>
        <source>The tactics could not be saved: %1</source>
        <translation>No se pudieron guardar las tácticas: %1</translation>
    </message>
    <message>
        <source>Edit tactic: %1</source>
        <translation>Editar táctica: %1</translation>
    </message>
    <message>
        <source>Save Changes</source>
        <translation>Guardar cambios</translation>
    </message>
    <message>
        <source>Rename tactic</source>
        <translation>Renombrar táctica</translation>
    </message>
    <message>
        <source>New name for &apos;%1&apos;:</source>
        <translation>Nuevo nombre para &apos;%1&apos;:</translation>
    </message>
    <message>
        <source>A tactic named &apos;%1&apos; already exists.</source>
        <translation>Ya existe una táctica llamada &apos;%1&apos;.</translation>
    </message>
    <message>
        <source>Duplicate tactic</source>
        <translation>Duplicar táctica</translation>
    </message>
    <message>
        <source>Name of the copy:</source>
        <translation>Nombre de la copia:</translation>
    </message>
    <message>
        <source> (copy)</source>
        <translation> (copia)</translation>
    </message>
    <message>
        <source>Delete tactic</source>
        <translation>Eliminar táctica</translation>
    </message>
    <message>
        <source>The last tactic of a save cannot be deleted. Create or import another one first.</source>
        <translation>No se puede eliminar la última táctica de una partida. Crea o importa otra antes.</translation>
    </message>
    <message>
        <source>Delete tactic &apos;%1&apos; from this save?

If it is a favourite, the favourite is reset; saved bridges of this tactic are removed. Updates do not restore it. If you may need it later, export it first.</source>
        <translation>¿Eliminar la táctica &apos;%1&apos; de esta partida?

Si es una favorita, la favorita se restablece; se eliminan los enlaces guardados de esta táctica. Las actualizaciones no la recuperan. Si puede que la necesites más adelante, expórtala antes.</translation>
    </message>
    <message>
        <source>Export tactic</source>
        <translation>Exportar táctica</translation>
    </message>
    <message>
        <source>Analyzer tactic (*.%1)</source>
        <translation>Táctica del analizador (*.%1)</translation>
    </message>
    <message>
        <source>The file %1 could not be written.</source>
        <translation>No se pudo escribir el archivo %1.</translation>
    </message>
    <message>
        <source>Tactic &apos;%1&apos; has been exported to %2.</source>
        <translation>La táctica &apos;%1&apos; se exportó a %2.</translation>
    </message>
    <message>
        <source>Import tactic</source>
        <translation>Importar táctica</translation>
    </message>
    <message>
        <source>Analyzer tactic (*.%1);;All files (*)</source>
        <translation>Táctica del analizador (*.%1);;Todos los archivos (*)</translation>
    </message>
    <message>
        <source>The file %1 could not be read.</source>
        <translation>No se pudo leer el archivo %1.</translation>
    </message>
    <message>
        <source>The file is not a valid analyzer tactic file or is damaged.

Details: %1</source>
        <translation>El archivo no es un archivo de táctica del analizador válido o está dañado.

Detalles: %1</translation>
    </message>
    <message>
        <source>The file comes from a newer version of the analyzer. Please update the analyzer to import it.</source>
        <translation>El archivo procede de una versión más reciente del analizador. Actualiza el analizador para importarlo.</translation>
    </message>
    <message>
        <source>The tactic &apos;%1&apos; belongs to %2, this save uses %3. Roles and slots of the FM versions do not match; import it into a save of the same version.</source>
        <translation>La táctica &apos;%1&apos; pertenece a %2 y esta partida usa %3. Los roles y puestos de las versiones de FM no coinciden; impórtala en una partida de la misma versión.</translation>
    </message>
    <message>
        <source>The tactic &apos;%1&apos; uses roles this save does not know and the file does not describe: %2</source>
        <translation>La táctica &apos;%1&apos; usa roles que esta partida no conoce y que el archivo no describe: %2</translation>
    </message>
    <message>
        <source>New custom roles will be added as well: %1</source>
        <translation>También se añadirán nuevos roles personalizados: %1</translation>
    </message>
    <message>
        <source>These roles already exist here with other weights or positions; the save keeps its own version: %1</source>
        <translation>Estos roles ya existen aquí con otros pesos o posiciones; la partida conserva su propia versión: %1</translation>
    </message>
    <message>
        <source>There already is a tactic named &apos;%1&apos;.</source>
        <translation>Ya hay una táctica llamada &apos;%1&apos;.</translation>
    </message>
    <message>
        <source>Import under a new name</source>
        <translation>Importar con un nombre nuevo</translation>
    </message>
    <message>
        <source>Replace existing</source>
        <translation>Reemplazar la existente</translation>
    </message>
    <message>
        <source>Name of the imported tactic:</source>
        <translation>Nombre de la táctica importada:</translation>
    </message>
    <message>
        <source>Import tactic &apos;%1&apos;?</source>
        <translation>¿Importar la táctica &apos;%1&apos;?</translation>
    </message>
    <message>
        <source>Tactic &apos;%1&apos; has been imported.</source>
        <translation>Se importó la táctica &apos;%1&apos;.</translation>
    </message>
</context>
<context>
    <name>fm::PageHelpers</name>
    <message>
        <source>Role in possession</source>
        <translation>Rol con posesión</translation>
    </message>
    <message>
        <source>Role out of possession</source>
        <translation>Rol sin posesión</translation>
    </message>
</context>
<context>
    <name>fm::PersonalityFilterWidget</name>
    <message>
        <source>Personality:</source>
        <translation>Personalidad:</translation>
    </message>
    <message>
        <source>🟢 Good</source>
        <translation>🟢 Buena</translation>
    </message>
    <message>
        <source>🟡 Neutral</source>
        <translation>🟡 Neutral</translation>
    </message>
    <message>
        <source>🔴 Bad</source>
        <translation>🔴 Mala</translation>
    </message>
    <message>
        <source>Specific…</source>
        <translation>Específica…</translation>
    </message>
    <message>
        <source>Specific (%1)</source>
        <translation>Específica (%1)</translation>
    </message>
</context>
<context>
    <name>fm::PlaceholderPage</name>
    <message>
        <source>This page is not available.</source>
        <translation>Esta página no está disponible.</translation>
    </message>
</context>
<context>
    <name>fm::PlayerComparisonPage</name>
    <message>
        <source>Pace</source>
        <translation>Velocidad</translation>
    </message>
    <message>
        <source>Finishing</source>
        <translation>Remate</translation>
    </message>
    <message>
        <source>Passing</source>
        <translation>Pase</translation>
    </message>
    <message>
        <source>Dribbling</source>
        <translation>Regate</translation>
    </message>
    <message>
        <source>Defending</source>
        <translation>Defensa</translation>
    </message>
    <message>
        <source>Physique</source>
        <translation>Físico</translation>
    </message>
    <message>
        <source>Mentality</source>
        <translation>Mentalidad</translation>
    </message>
    <message>
        <source>Shot stopping</source>
        <translation>Paradas</translation>
    </message>
    <message>
        <source>Aerial control</source>
        <translation>Juego aéreo</translation>
    </message>
    <message>
        <source>Distribution</source>
        <translation>Distribución</translation>
    </message>
    <message>
        <source>Sweeping</source>
        <translation>Salidas</translation>
    </message>
    <message>
        <source>Player Comparison</source>
        <translation>Comparación de jugadores</translation>
    </message>
    <message>
        <source>Tactic:</source>
        <translation>Táctica:</translation>
    </message>
    <message>
        <source>Role:</source>
        <translation>Rol:</translation>
    </message>
    <message>
        <source>Pool:</source>
        <translation>Grupo:</translation>
    </message>
    <message>
        <source>My Club</source>
        <translation>Mi club</translation>
    </message>
    <message>
        <source>National Squad</source>
        <translation>Selección nacional</translation>
    </message>
    <message>
        <source>All Players</source>
        <translation>Todos los jugadores</translation>
    </message>
    <message>
        <source>Check up to 5 players to compare them.</source>
        <translation>Marca hasta 5 jugadores para compararlos.</translation>
    </message>
    <message>
        <source>Playing Areas</source>
        <translation>Zonas de juego</translation>
    </message>
    <message>
        <source>Meta Attribute Profile</source>
        <translation>Perfil de meta-atributos</translation>
    </message>
    <message>
        <source>Detailed Attribute Comparison</source>
        <translation>Comparación detallada de atributos</translation>
    </message>
    <message>
        <source>All Roles</source>
        <translation>Todos los roles</translation>
    </message>
    <message>
        <source>No players with this role found in the selected pool.</source>
        <translation>No se encontraron jugadores con este rol en el grupo seleccionado.</translation>
    </message>
    <message>
        <source>Check up to 5 players to compare them (%1 available).</source>
        <translation>Marca hasta 5 jugadores para compararlos (%1 disponibles).</translation>
    </message>
    <message>
        <source>Highest Prio</source>
        <translation>Prioridad máxima</translation>
    </message>
    <message>
        <source>High Prio</source>
        <translation>Prioridad alta</translation>
    </message>
    <message>
        <source>Medium Prio</source>
        <translation>Prioridad media</translation>
    </message>
    <message>
        <source>Key</source>
        <translation>Clave</translation>
    </message>
    <message>
        <source>Preferred</source>
        <translation>Preferido</translation>
    </message>
    <message>
        <source>Goalkeeper Meta Attribute Profile</source>
        <translation>Perfil de meta-atributos de portero</translation>
    </message>
    <message>
        <source>Extremely important</source>
        <translation>Extremadamente importante</translation>
    </message>
    <message>
        <source>Important</source>
        <translation>Importante</translation>
    </message>
    <message>
        <source>Good</source>
        <translation>Bueno</translation>
    </message>
    <message>
        <source>Outfield Meta Attribute Profile</source>
        <translation>Perfil de meta-atributos de jugador de campo</translation>
    </message>
    <message>
        <source>Age</source>
        <translation>Edad</translation>
    </message>
    <message>
        <source>Club</source>
        <translation>Club</translation>
    </message>
    <message>
        <source>Position</source>
        <translation>Posición</translation>
    </message>
    <message>
        <source>Personality</source>
        <translation>Personalidad</translation>
    </message>
    <message>
        <source>Height</source>
        <translation>Altura</translation>
    </message>
    <message>
        <source>Preferred Foot</source>
        <translation>Pierna buena</translation>
    </message>
    <message>
        <source>Wage</source>
        <translation>Salario</translation>
    </message>
    <message>
        <source>Market Value</source>
        <translation>Valor de mercado</translation>
    </message>
    <message>
        <source>Playing Time</source>
        <translation>Tiempo de juego</translation>
    </message>
    <message>
        <source>Best roles (DWRS)</source>
        <translation>Mejores roles (DWRS)</translation>
    </message>
    <message>
        <source>+%1 more</source>
        <translation>+%1 más</translation>
    </message>
    <message>
        <source>All assigned roles:</source>
        <translation>Todos los roles asignados:</translation>
    </message>
</context>
<context>
    <name>fm::PlayerProfilePage</name>
    <message>
        <source>Player Profile</source>
        <translation>Perfil del jugador</translation>
    </message>
    <message>
        <source>My club</source>
        <translation>Mi club</translation>
    </message>
    <message>
        <source>Second team</source>
        <translation>Filial</translation>
    </message>
    <message>
        <source>Scouted</source>
        <translation>Ojeados</translation>
    </message>
    <message>
        <source>National squad</source>
        <translation>Convocatoria de la selección</translation>
    </message>
    <message>
        <source>All players</source>
        <translation>Todos los jugadores</translation>
    </message>
    <message>
        <source>Search players</source>
        <translation>Buscar jugadores</translation>
    </message>
    <message>
        <source>Squad</source>
        <translation>Plantilla</translation>
    </message>
    <message>
        <source>Pick a player from the list, sorted by team part</source>
        <translation>Elige un jugador de la lista, ordenada por parte del equipo</translation>
    </message>
    <message>
        <source>Market Value</source>
        <translation>Valor de mercado</translation>
    </message>
    <message>
        <source>Wage</source>
        <translation>Salario</translation>
    </message>
    <message>
        <source>Avg. Rating</source>
        <translation>Calificación media</translation>
    </message>
    <message>
        <source>Update this player from an export file (HTML or CSV)</source>
        <translation>Actualizar este jugador desde un archivo de exportación (HTML o CSV)</translation>
    </message>
    <message>
        <source>Upload an FM export that contains ONLY this player. The data is written directly onto this profile — even if the UID in the file differs (e.g. a missing &apos;r-&apos; prefix). Assigned roles, primary role and transfer/loan settings are preserved.</source>
        <translation>Carga una exportación de FM que contenga SOLO a este jugador. Los datos se escriben directamente en este perfil, aunque el UID del archivo sea distinto (p. ej., si falta el prefijo &apos;r-&apos;). Se conservan los roles asignados, el rol principal y los ajustes de traspaso/cesión.</translation>
    </message>
    <message>
        <source>No file selected…</source>
        <translation>Ningún archivo seleccionado…</translation>
    </message>
    <message>
        <source>Browse…</source>
        <translation>Examinar…</translation>
    </message>
    <message>
        <source>Update Player</source>
        <translation>Actualizar jugador</translation>
    </message>
    <message>
        <source>Select FM export (HTML or CSV)</source>
        <translation>Elegir exportación de FM (HTML o CSV)</translation>
    </message>
    <message>
        <source>FM exports (*.html *.htm *.csv);;All files (*)</source>
        <translation>Exportaciones de FM (*.html *.htm *.csv);;Todos los archivos (*)</translation>
    </message>
    <message>
        <source>Roles (best first)</source>
        <translation>Roles (el mejor primero)</translation>
    </message>
    <message>
        <source>in possession</source>
        <translation>con posesión</translation>
    </message>
    <message>
        <source>out of possession</source>
        <translation>sin posesión</translation>
    </message>
    <message>
        <source>All Roles</source>
        <translation>Todos los roles</translation>
    </message>
    <message>
        <source>In possession only (IP)</source>
        <translation>Solo con posesión (CP)</translation>
    </message>
    <message>
        <source>Out of possession only (OOP)</source>
        <translation>Solo sin posesión (SP)</translation>
    </message>
    <message>
        <source>Which roles are shown as tiles.</source>
        <translation>Qué roles se muestran como fichas.</translation>
    </message>
    <message>
        <source>🌱 Talent Projection</source>
        <translation>🌱 Proyección de talento</translation>
    </message>
    <message>
        <source>🎯 Training Recommendation</source>
        <translation>🎯 Recomendación de entrenamiento</translation>
    </message>
    <message>
        <source>Role:</source>
        <translation>Rol:</translation>
    </message>
    <message>
        <source>Attribute Overview</source>
        <translation>Resumen de atributos</translation>
    </message>
    <message>
        <source>DWRS Development</source>
        <translation>Evolución DWRS</translation>
    </message>
    <message>
        <source>Stored changes before the current value</source>
        <translation>Cambios guardados antes del valor actual</translation>
    </message>
    <message>
        <source>History by in-game date</source>
        <translation>Historial por fecha del juego</translation>
    </message>
    <message>
        <source>In-game date</source>
        <translation>Fecha del juego</translation>
    </message>
    <message>
        <source>Changed attributes</source>
        <translation>Atributos modificados</translation>
    </message>
    <message>
        <source>No history yet. Each time an FM27 save is read in, the analyzer keeps one state per in-game month: for your squad, the second team, the shortlist, the national squad and players from your scouting, or for all players if you choose (Settings → History and data freshness).</source>
        <translation>Todavía no hay historial. Cada vez que se lee una partida de FM27, el analizador guarda un estado por mes del juego: para tu plantilla, la filial, la preselección, la convocatoria de la selección y los jugadores de tu ojeo, o para todos los jugadores si así lo eliges (Ajustes → Historial y actualidad de los datos).</translation>
    </message>
    <message>
        <source>This player has no rated roles yet. Assign roles to him under Roles &amp; Tactics → Assign Roles.</source>
        <translation>Este jugador todavía no tiene roles valorados. Asígnale roles en Roles y tácticas → Asignar roles.</translation>
    </message>
    <message>
        <source>Goalkeepers</source>
        <translation>Porteros</translation>
    </message>
    <message>
        <source>Defence</source>
        <translation>Defensa</translation>
    </message>
    <message>
        <source>Midfield</source>
        <translation>Mediocampo</translation>
    </message>
    <message>
        <source>Attack</source>
        <translation>Ataque</translation>
    </message>
    <message>
        <source>No players in this selection</source>
        <translation>No hay jugadores en esta selección</translation>
    </message>
    <message>
        <source>No player selected</source>
        <translation>Ningún jugador seleccionado</translation>
    </message>
    <message>
        <source>%1 years</source>
        <translation>%1 años</translation>
    </message>
    <message>
        <source>Primary role %1</source>
        <translation>Rol principal %1</translation>
    </message>
    <message>
        <source>Retired (missed full exports: %1)</source>
        <translation>Retired (exportaciones completas perdidas: %1)</translation>
    </message>
    <message>
        <source>Data outdated (missed full exports: %1)</source>
        <translation>Datos desactualizados (exportaciones completas perdidas: %1)</translation>
    </message>
    <message>
        <source>missed full exports: %1</source>
        <translation>exportaciones completas perdidas: %1</translation>
    </message>
    <message>
        <source>Data current</source>
        <translation>Datos actuales</translation>
    </message>
    <message>
        <source>Yes, this file is definitely an update for %1.</source>
        <translation>Sí, este archivo es sin duda una actualización de %1.</translation>
    </message>
    <message>
        <source>The rating is based on the available attributes (%1 % of the role weight). Missing: %2.</source>
        <translation>La valoración se basa en los atributos disponibles (%1 % del peso del rol). Faltan: %2.</translation>
    </message>
    <message>
        <source>&lt;b style=&apos;font-size:14pt;&apos;&gt;Talent score (U%1): %2&lt;/b&gt;&lt;br/&gt;Best role DWRS &lt;b&gt;%3%&lt;/b&gt; + development headroom (%1−%4 years) + mentality (Det %5 / Wor %6) + personality (%7).</source>
        <translation>&lt;b style=&apos;font-size:14pt;&apos;&gt;Puntuación de talento (Sub-%1): %2&lt;/b&gt;&lt;br/&gt;DWRS del mejor rol &lt;b&gt;%3%&lt;/b&gt; + margen de progresión (%1−%4 años) + mentalidad (Det %5 / Sac %6) + personalidad (%7).</translation>
    </message>
    <message>
        <source>Analysis as %1</source>
        <translation>Análisis como %1</translation>
    </message>
    <message>
        <source>Strengths</source>
        <translation>Puntos fuertes</translation>
    </message>
    <message>
        <source>No outstanding strengths.</source>
        <translation>Sin puntos fuertes destacados.</translation>
    </message>
    <message>
        <source>Weaknesses</source>
        <translation>Puntos débiles</translation>
    </message>
    <message>
        <source>No notable weaknesses.</source>
        <translation>Sin puntos débiles notables.</translation>
    </message>
    <message>
        <source>Key Attributes</source>
        <translation>Atributos clave</translation>
    </message>
    <message>
        <source>Preferred Attributes</source>
        <translation>Atributos preferidos</translation>
    </message>
    <message>
        <source>No attribute definitions for this role.</source>
        <translation>No hay definiciones de atributos para este rol.</translation>
    </message>
    <message>
        <source>No historical DWRS data yet. Import more snapshots over time to see the development.</source>
        <translation>Todavía no hay datos históricos de DWRS. Importa más instantáneas con el tiempo para ver la evolución.</translation>
    </message>
    <message>
        <source>%1: %2</source>
        <translation>%1: %2</translation>
    </message>
    <message>
        <source>Profile switches (marked in the chart, no development across a switch): %1</source>
        <translation>Cambios de perfil (marcados en el gráfico, sin evolución a través de un cambio): %1</translation>
    </message>
    <message>
        <source>%1 since %2</source>
        <translation>%1 desde %2</translation>
    </message>
    <message>
        <source>previously %1</source>
        <translation>antes %1</translation>
    </message>
    <message>
        <source>In-game state %1</source>
        <translation>Estado del juego %1</translation>
    </message>
    <message>
        <source>Season %1 (end)</source>
        <translation>Temporada %1 (final)</translation>
    </message>
    <message>
        <source>first state</source>
        <translation>primer estado</translation>
    </message>
    <message>
        <source>Outline = role in “%1”:</source>
        <translation>Contorno = rol en “%1”:</translation>
    </message>
    <message>
        <source>✅ %1 was updated from the file.</source>
        <translation>✅ %1 se actualizó desde el archivo.</translation>
    </message>
    <message>
        <source> (Name in the file: &apos;%1&apos;.)</source>
        <translation> (Nombre en el archivo: &apos;%1&apos;.)</translation>
    </message>
    <message>
        <source>No trainable role from &lt;i&gt;positions ∩ favorite tactic&lt;/i&gt;. Set a favorite tactic in the settings.</source>
        <translation>Ningún rol entrenable de &lt;i&gt;posiciones ∩ táctica favorita&lt;/i&gt;. Elige una táctica favorita en los ajustes.</translation>
    </message>
    <message>
        <source>There is currently no useful training method for this role (attributes already high or locked by age).</source>
        <translation>Ahora mismo no hay ningún método de entrenamiento útil para este rol (atributos ya altos o bloqueados por la edad).</translation>
    </message>
    <message>
        <source>Training methods in this order:</source>
        <translation>Métodos de entrenamiento en este orden:</translation>
    </message>
    <message>
        <source>mental, trainable lifelong</source>
        <translation>mental, entrenable toda la vida</translation>
    </message>
    <message>
        <source>limited by age</source>
        <translation>limitado por la edad</translation>
    </message>
    <message>
        <source>still fully trainable</source>
        <translation>todavía totalmente entrenable</translation>
    </message>
    <message>
        <source>⚠ Average rating below 7.0 — currently develops only slowly.</source>
        <translation>⚠ Calificación media inferior a 7,0: ahora mismo progresa solo despacio.</translation>
    </message>
</context>
<context>
    <name>fm::RadarChartWidget</name>
    <message>
        <source>Select a player to see the comparison.</source>
        <translation>Selecciona un jugador para ver la comparación.</translation>
    </message>
</context>
<context>
    <name>fm::RatingCurveEditor</name>
    <message>
        <source>Contribution curve</source>
        <translation>Curva de contribución</translation>
    </message>
    <message>
        <source>Total weight</source>
        <translation>Peso total</translation>
    </message>
    <message>
        <source>Total contribution</source>
        <translation>Contribución total</translation>
    </message>
    <message>
        <source>Increment per attribute point</source>
        <translation>Incremento por punto de atributo</translation>
    </message>
    <message>
        <source>Curve display</source>
        <translation>Visualización de la curva</translation>
    </message>
    <message>
        <source>Left/Right selects a point. Up/Down changes its contribution.</source>
        <translation>Izquierda/Derecha selecciona un punto. Arriba/Abajo cambia su contribución.</translation>
    </message>
    <message>
        <source>Contribution at attribute level %1</source>
        <translation>Contribución en el nivel de atributo %1</translation>
    </message>
    <message>
        <source>Linear</source>
        <translation>Lineal</translation>
    </message>
    <message>
        <source>Plateau from</source>
        <translation>Meseta desde</translation>
    </message>
    <message>
        <source>Plateau start</source>
        <translation>Inicio de la meseta</translation>
    </message>
    <message>
        <source>Reset</source>
        <translation>Restablecer</translation>
    </message>
    <message>
        <source>Undo</source>
        <translation>Deshacer</translation>
    </message>
    <message>
        <source>Redo</source>
        <translation>Rehacer</translation>
    </message>
    <message>
        <source>Contributions must be finite and must not decrease. The change was not applied.</source>
        <translation>Las contribuciones deben ser finitas y no pueden disminuir. No se aplicó el cambio.</translation>
    </message>
    <message>
        <source>Weight sets the overall importance. The curve distributes the contribution across attribute levels.</source>
        <translation>El peso fija la importancia global. La curva reparte la contribución entre los niveles de atributo.</translation>
    </message>
</context>
<context>
    <name>fm::RatingProfileEditor</name>
    <message>
        <source>Rating profile</source>
        <translation>Perfil de valoración</translation>
    </message>
    <message>
        <source>New</source>
        <translation>Nuevo</translation>
    </message>
    <message>
        <source>Import</source>
        <translation>Importar</translation>
    </message>
    <message>
        <source>Export</source>
        <translation>Exportar</translation>
    </message>
    <message>
        <source>Delete</source>
        <translation>Eliminar</translation>
    </message>
    <message>
        <source>Profile name</source>
        <translation>Nombre del perfil</translation>
    </message>
    <message>
        <source>Use for this save</source>
        <translation>Usar para esta partida</translation>
    </message>
    <message>
        <source>The profile has unsaved changes. Save first and then use it?</source>
        <translation>El perfil tiene cambios sin guardar. ¿Guardarlo primero y luego usarlo?</translation>
    </message>
    <message>
        <source>Key attribute factor</source>
        <translation>Factor de atributos clave</translation>
    </message>
    <message>
        <source>Preferable attribute factor</source>
        <translation>Factor de atributos preferibles</translation>
    </message>
    <message>
        <source>Use</source>
        <translation>Usar</translation>
    </message>
    <message>
        <source>Role emphasis</source>
        <translation>Énfasis del rol</translation>
    </message>
    <message>
        <source>Goalkeeper role emphasis</source>
        <translation>Énfasis del rol de portero</translation>
    </message>
    <message>
        <source>What is role emphasis?</source>
        <translation>¿Qué es el énfasis del rol?</translation>
    </message>
    <message>
        <source>The base curves of a profile are the same for every role. The factors for key and preferable attributes only strengthen attributes that already have a weight. In the FM27 profile, for example, Finishing, Passing or Tackling have hardly any base weight, so a player&apos;s roles would otherwise barely differ.

The role share gives every key and preferable attribute of the role an extra, evenly rising weight (key 1.5 times). The percentage is the share of this role part in the finished rating; the scale stays 0 to 100.

Goalkeeper roles list almost the same attributes. Their role share therefore only counts the attributes in which a role differs from the other goalkeeper roles of the same phase (never Eccentricity). The percentage applies to the role with the most differences; the others get proportionally less.

On the test save the FM27 profile with 33 % predicts the average rating better than without (correlation 0.207 instead of 0.188) and separates the roles more clearly. Without the tick the profile only uses the base curves.</source>
        <translation>Las curvas base de un perfil son iguales para todos los roles. Los factores de atributos clave y preferibles solo refuerzan atributos que ya tienen peso. En el perfil de FM27, por ejemplo, Remate, Pase o Entradas casi no tienen peso base, así que los roles de un jugador apenas se diferenciarían.

La parte del rol da a cada atributo clave y preferible del rol un peso adicional que sube de forma uniforme (clave 1,5 veces). El porcentaje es la parte de este componente del rol en la valoración final; la escala sigue siendo de 0 a 100.

Los roles de portero enumeran casi los mismos atributos. Por eso su parte del rol solo cuenta los atributos en los que un rol se diferencia de los demás roles de portero de la misma fase (nunca Excentricidad). El porcentaje se aplica al rol con más diferencias; los demás reciben proporcionalmente menos.

En la partida de prueba, el perfil de FM27 con un 33 % predice la calificación media mejor que sin él (correlación 0,207 en lugar de 0,188) y separa los roles con más claridad. Sin la marca, el perfil solo usa las curvas base.</translation>
    </message>
    <message>
        <source>Unsaved draft. Existing ratings remain unchanged.</source>
        <translation>Borrador sin guardar. Las valoraciones existentes no cambian.</translation>
    </message>
    <message>
        <source>Search attributes</source>
        <translation>Buscar atributos</translation>
    </message>
    <message>
        <source>Attributes</source>
        <translation>Atributos</translation>
    </message>
    <message>
        <source>Attribute category</source>
        <translation>Categoría de atributo</translation>
    </message>
    <message>
        <source>All attributes</source>
        <translation>Todos los atributos</translation>
    </message>
    <message>
        <source>Technical</source>
        <translation>Técnica</translation>
    </message>
    <message>
        <source>Mental</source>
        <translation>Mental</translation>
    </message>
    <message>
        <source>Physical</source>
        <translation>Físico</translation>
    </message>
    <message>
        <source>Goalkeeping</source>
        <translation>Portería</translation>
    </message>
    <message>
        <source>Save profile</source>
        <translation>Guardar perfil</translation>
    </message>
    <message>
        <source>Save as new profile</source>
        <translation>Guardar como perfil nuevo</translation>
    </message>
    <message>
        <source>Restore original</source>
        <translation>Restaurar original</translation>
    </message>
    <message>
        <source>Discard draft</source>
        <translation>Descartar borrador</translation>
    </message>
    <message>
        <source>Discard unsaved profile changes?</source>
        <translation>¿Descartar los cambios del perfil sin guardar?</translation>
    </message>
    <message>
        <source> · Customized</source>
        <translation> · Personalizado</translation>
    </message>
    <message>
        <source>Edit and exchange profiles. Saving does not change the save; “Use for this save” recalculates with the saved profile.</source>
        <translation>Edita e intercambia perfiles. Guardar no cambia la partida; “Usar para esta partida” recalcula con el perfil guardado.</translation>
    </message>
    <message>
        <source>One vs One</source>
        <translation>Uno contra uno</translation>
    </message>
    <message>
        <source>Acceleration</source>
        <translation>Aceleración</translation>
    </message>
    <message>
        <source>Aerial Reach</source>
        <translation>Alcance aéreo</translation>
    </message>
    <message>
        <source>Aggression</source>
        <translation>Agresividad</translation>
    </message>
    <message>
        <source>Agility</source>
        <translation>Agilidad</translation>
    </message>
    <message>
        <source>Anticipation</source>
        <translation>Anticipación</translation>
    </message>
    <message>
        <source>Balance</source>
        <translation>Equilibrio</translation>
    </message>
    <message>
        <source>Bravery</source>
        <translation>Valentía</translation>
    </message>
    <message>
        <source>Command of Area</source>
        <translation>Mando en el área</translation>
    </message>
    <message>
        <source>Concentration</source>
        <translation>Concentración</translation>
    </message>
    <message>
        <source>Composure</source>
        <translation>Serenidad</translation>
    </message>
    <message>
        <source>Corners</source>
        <translation>Saques de esquina</translation>
    </message>
    <message>
        <source>Crossing</source>
        <translation>Centros</translation>
    </message>
    <message>
        <source>Decisions</source>
        <translation>Decisiones</translation>
    </message>
    <message>
        <source>Determination</source>
        <translation>Determinación</translation>
    </message>
    <message>
        <source>Dribbling</source>
        <translation>Regate</translation>
    </message>
    <message>
        <source>Finishing</source>
        <translation>Remate</translation>
    </message>
    <message>
        <source>First Touch</source>
        <translation>Control</translation>
    </message>
    <message>
        <source>Flair</source>
        <translation>Talento</translation>
    </message>
    <message>
        <source>Handling</source>
        <translation>Blocaje</translation>
    </message>
    <message>
        <source>Heading</source>
        <translation>Cabeceo</translation>
    </message>
    <message>
        <source>Jumping Reach</source>
        <translation>Alcance de salto</translation>
    </message>
    <message>
        <source>Kicking</source>
        <translation>Saques de puerta</translation>
    </message>
    <message>
        <source>Leadership</source>
        <translation>Liderazgo</translation>
    </message>
    <message>
        <source>Long Shots</source>
        <translation>Tiros lejanos</translation>
    </message>
    <message>
        <source>Marking</source>
        <translation>Marcaje</translation>
    </message>
    <message>
        <source>Off the Ball</source>
        <translation>Desmarques</translation>
    </message>
    <message>
        <source>Pace</source>
        <translation>Velocidad</translation>
    </message>
    <message>
        <source>Passing</source>
        <translation>Pase</translation>
    </message>
    <message>
        <source>Positioning</source>
        <translation>Colocación</translation>
    </message>
    <message>
        <source>Reflexes</source>
        <translation>Reflejos</translation>
    </message>
    <message>
        <source>Rushing Out (Tendency)</source>
        <translation>Salidas (tendencia)</translation>
    </message>
    <message>
        <source>Stamina</source>
        <translation>Resistencia</translation>
    </message>
    <message>
        <source>Strength</source>
        <translation>Fuerza</translation>
    </message>
    <message>
        <source>Tackling</source>
        <translation>Entradas</translation>
    </message>
    <message>
        <source>Teamwork</source>
        <translation>Trabajo de equipo</translation>
    </message>
    <message>
        <source>Technique</source>
        <translation>Técnica</translation>
    </message>
    <message>
        <source>Throwing</source>
        <translation>Saques de mano</translation>
    </message>
    <message>
        <source>Vision</source>
        <translation>Visión</translation>
    </message>
    <message>
        <source>Work Rate</source>
        <translation>Sacrificio</translation>
    </message>
    <message>
        <source>Communication</source>
        <translation>Comunicación</translation>
    </message>
    <message>
        <source>Eccentricity</source>
        <translation>Excentricidad</translation>
    </message>
    <message>
        <source>Natural Fitness</source>
        <translation>Recuperación física</translation>
    </message>
    <message>
        <source>Free Kick Taking</source>
        <translation>Tiros libres</translation>
    </message>
    <message>
        <source>Long Throws</source>
        <translation>Saques largos</translation>
    </message>
    <message>
        <source>Penalty Taking</source>
        <translation>Penaltis</translation>
    </message>
    <message>
        <source>Punching</source>
        <translation>Puños</translation>
    </message>
    <message>
        <source>The Classic method calculates exactly as in 2.2.3 and has no role emphasis.</source>
        <translation>El método Clásico calcula exactamente como en 2.2.3 y no tiene énfasis del rol.</translation>
    </message>
    <message>
        <source>This profile does not match the save&apos;s Football Manager version.</source>
        <translation>Este perfil no coincide con la versión de Football Manager de la partida.</translation>
    </message>
    <message>
        <source> · Active</source>
        <translation> · Activo</translation>
    </message>
    <message>
        <source> · %1 only</source>
        <translation> · solo %1</translation>
    </message>
    <message>
        <source>Investigated – fitted measurement curve</source>
        <translation>Investigado: curva de medición ajustada</translation>
    </message>
    <message>
        <source>Classified as noise – editable</source>
        <translation>Clasificado como ruido: editable</translation>
    </message>
    <message>
        <source>Not investigated – editable</source>
        <translation>No investigado: editable</translation>
    </message>
    <message>
        <source>Previous DWRS rating basis</source>
        <translation>Base de valoración DWRS anterior</translation>
    </message>
    <message>
        <source>Disabled – editable</source>
        <translation>Desactivado: editable</translation>
    </message>
    <message>
        <source>Active</source>
        <translation>Activo</translation>
    </message>
    <message>
        <source>Hidden attribute – counts only for saves where reading hidden attributes is switched on (Settings → Import). Players without a value are rated without it.</source>
        <translation>Atributo oculto: solo cuenta en partidas en las que la lectura de atributos ocultos está activada (Ajustes → Importación). Los jugadores sin valor se valoran sin él.</translation>
    </message>
    <message>
        <source>New profile</source>
        <translation>Nuevo perfil</translation>
    </message>
    <message>
        <source>Delete profile</source>
        <translation>Eliminar perfil</translation>
    </message>
    <message>
        <source>Delete this profile?</source>
        <translation>¿Eliminar este perfil?</translation>
    </message>
    <message>
        <source>Import profile</source>
        <translation>Importar perfil</translation>
    </message>
    <message>
        <source>JSON profiles (*.json)</source>
        <translation>Perfiles JSON (*.json)</translation>
    </message>
    <message>
        <source>Import as new profile</source>
        <translation>Importar como perfil nuevo</translation>
    </message>
    <message>
        <source>A profile with this ID or name already exists. Enter a new name:</source>
        <translation>Ya existe un perfil con esta ID o este nombre. Introduce un nombre nuevo:</translation>
    </message>
    <message>
        <source>Export profile draft</source>
        <translation>Exportar borrador del perfil</translation>
    </message>
    <message>
        <source>Name or ID already exists. Please use a different name.</source>
        <translation>El nombre o la ID ya existen. Usa otro nombre.</translation>
    </message>
    <message>
        <source>The profile library has changed. Please reopen settings before saving.</source>
        <translation>La biblioteca de perfiles ha cambiado. Vuelve a abrir los ajustes antes de guardar.</translation>
    </message>
    <message>
        <source>The profile could not be saved or loaded. Check the name, file format, curve validity and write permissions.</source>
        <translation>No se pudo guardar o cargar el perfil. Revisa el nombre, el formato del archivo, la validez de las curvas y los permisos de escritura.</translation>
    </message>
</context>
<context>
    <name>fm::RegistrationPage</name>
    <message>
        <source>Squad Registration</source>
        <translation>Inscripción de la plantilla</translation>
    </message>
    <message>
        <source>Competition:</source>
        <translation>Competición:</translation>
    </message>
    <message>
        <source>Apply recommendation</source>
        <translation>Aplicar recomendación</translation>
    </message>
    <message>
        <source>Sets the ticks to the assistant&apos;s proposal.</source>
        <translation>Pone las marcas según la propuesta del asistente.</translation>
    </message>
    <message>
        <source>Save squad list</source>
        <translation>Guardar lista de inscritos</translation>
    </message>
    <message>
        <source>Saves the ticked players as this competition&apos;s registered list. Best XI uses it, and later changes (transfers, new markers) become visible.</source>
        <translation>Guarda a los jugadores marcados como lista de inscritos de esta competición. El Mejor XI la usa, y los cambios posteriores (traspasos, nuevas marcas) se hacen visibles.</translation>
    </message>
    <message>
        <source>no limit</source>
        <translation>sin límite</translation>
    </message>
    <message>
        <source>Maximum total wages of all registered players, as set by the league (e.g. LaLiga). If the amount changes in the game, just adjust it here. The proposal registers the players with promised playing time first (star, important player, regular starter, first-choice goalkeeper) and spends the rest so that the starting XI, B team and depth stay as strong as possible. 0 = no limit.</source>
        <translation>Salario total máximo de todos los jugadores inscritos, según lo fije la liga (p. ej., LaLiga). Si la cantidad cambia en el juego, ajústala aquí. La propuesta inscribe primero a los jugadores con tiempo de juego prometido (estrella, jugador importante, titular habitual, portero titular) y reparte el resto para que el once inicial, el equipo B y el fondo de armario sean lo más fuertes posible. 0 = sin límite.</translation>
    </message>
    <message>
        <source>none</source>
        <translation>ninguno</translation>
    </message>
    <message>
        <source>Players earning less may not be registered. 0 = none.</source>
        <translation>Los jugadores que cobran menos no se pueden inscribir. 0 = ninguno.</translation>
    </message>
    <message>
        <source>per week</source>
        <translation>por semana</translation>
    </message>
    <message>
        <source>per month</source>
        <translation>por mes</translation>
    </message>
    <message>
        <source>per year</source>
        <translation>por año</translation>
    </message>
    <message>
        <source>Period both amounts refer to, as the game shows them.</source>
        <translation>Periodo al que se refieren ambas cantidades, tal como las muestra el juego.</translation>
    </message>
    <message>
        <source>Wage budget:</source>
        <translation>Presupuesto salarial:</translation>
    </message>
    <message>
        <source>Minimum wage:</source>
        <translation>Salario mínimo:</translation>
    </message>
    <message>
        <source>Registered for the league</source>
        <translation>Inscritos para la liga</translation>
    </message>
    <message>
        <source>Registered</source>
        <translation>Inscritos</translation>
    </message>
    <message>
        <source>Name</source>
        <translation>Nombre</translation>
    </message>
    <message>
        <source>Age</source>
        <translation>Edad</translation>
    </message>
    <message>
        <source>Position</source>
        <translation>Posición</translation>
    </message>
    <message>
        <source>Team</source>
        <translation>Equipo</translation>
    </message>
    <message>
        <source>Registration</source>
        <translation>Inscripción</translation>
    </message>
    <message>
        <source>Got it</source>
        <translation>Entendido</translation>
    </message>
    <message>
        <source>Takes the current state as the new reference without saving the list.</source>
        <translation>Toma el estado actual como nueva referencia sin guardar la lista.</translation>
    </message>
    <message>
        <source>Tick every player you have actually registered in the game and save the list — Best XI then works with it. The ticks start as the recommendation, after saving they show your list. Orange: tick and recommendation differ. Sort: click a column header (default: position, goalkeeper to striker, right before left).</source>
        <translation>Marca a cada jugador que hayas inscrito realmente en el juego y guarda la lista; el Mejor XI trabajará con ella. Las marcas empiezan como la recomendación y, tras guardar, muestran tu lista. Naranja: la marca y la recomendación difieren. Ordenar: haz clic en una cabecera de columna (por defecto: posición, de portero a delantero, derecha antes que izquierda).</translation>
    </message>
    <message>
        <source>Registered</source>
        <comment>registration list</comment>
        <translation>Inscrito</translation>
    </message>
    <message>
        <source>Recommendation</source>
        <translation>Recomendación</translation>
    </message>
    <message>
        <source>Training status</source>
        <translation>Estado de entrenamiento</translation>
    </message>
    <message>
        <source>Need</source>
        <translation>Necesidad</translation>
    </message>
    <message>
        <source>DWRS</source>
        <translation>DWRS</translation>
    </message>
    <message>
        <source>Wage</source>
        <translation>Salario</translation>
    </message>
    <message>
        <source>Note</source>
        <translation>Nota</translation>
    </message>
    <message>
        <source>Champions / Europa / Conference League (List A)</source>
        <translation>Champions / Europa / Conference League (lista A)</translation>
    </message>
    <message>
        <source>%1 has no squad list: up to 99 players are eligible. Untick the players below who are not registered in the game.</source>
        <translation>%1 no tiene lista de inscritos: pueden jugar hasta 99 jugadores. Desmarca abajo a los jugadores que no estén inscritos en el juego.</translation>
    </message>
    <message>
        <source>The only limit is at most 4 non-EU players in the squad. That is decided by transfers, not by registration, so keep an eye on it there.</source>
        <translation>El único límite es un máximo de 4 extracomunitarios en la plantilla. Eso se decide con los traspasos, no con la inscripción, así que vigílalo ahí.</translation>
    </message>
    <message>
        <source>Please choose your club first (Overview or Settings).</source>
        <translation>Elige primero tu club (Resumen o Ajustes).</translation>
    </message>
    <message>
        <source>No registration rules are stored for %1 yet. The squad list is not available for this version yet.</source>
        <translation>Todavía no hay reglas de inscripción guardadas para %1. La lista de inscritos aún no está disponible para esta versión.</translation>
    </message>
    <message>
        <source>Build your squad list for league and European competitions here. First switch on the registration rules: Settings → Squad Registration.</source>
        <translation>Prepara aquí tu lista de inscritos para la liga y las competiciones europeas. Primero activa las reglas de inscripción: Ajustes → Inscripción de la plantilla.</translation>
    </message>
    <message>
        <source>Pool: first team + second team (%1 players, retired excluded). Ranking from starting XI, B-team and squad depth of: %2. Change markers via right-click → Registration — the proposal recalculates immediately.</source>
        <translation>Grupo: primer equipo + filial (%1 jugadores, sin retirados). Clasificación según el once inicial, el equipo B y el fondo de armario de: %2. Cambia las marcas con clic derecho → Inscripción; la propuesta se recalcula al instante.</translation>
    </message>
    <message>
        <source>no tactic available</source>
        <translation>no hay ninguna táctica disponible</translation>
    </message>
    <message>
        <source>%1 of %2 players registered.</source>
        <translation>%1 de %2 jugadores inscritos.</translation>
    </message>
    <message>
        <source>Best XI and Overview leave out: %1</source>
        <translation>El Mejor XI y el Resumen excluyen: %1</translation>
    </message>
    <message>
        <source>Non-HG quota full</source>
        <translation>Cupo de no formados en el país lleno</translation>
    </message>
    <message>
        <source>only club-grown places left</source>
        <translation>solo quedan plazas para formados en el club</translation>
    </message>
    <message>
        <source>below minimum wage</source>
        <translation>por debajo del salario mínimo</translation>
    </message>
    <message>
        <source>over the wage budget</source>
        <translation>por encima del presupuesto salarial</translation>
    </message>
    <message>
        <source>non-EU places full</source>
        <translation>plazas de extracomunitarios llenas</translation>
    </message>
    <message>
        <source>marked as cannot be registered</source>
        <translation>marcado como no inscribible</translation>
    </message>
    <message>
        <source>List full</source>
        <translation>Lista llena</translation>
    </message>
    <message>
        <source>List B</source>
        <translation>Lista B</translation>
    </message>
    <message>
        <source>Registered in the game. &apos;%1&apos; is eligible without a slot.</source>
        <translation>Inscrito en el juego. &apos;%1&apos; puede jugar sin plaza.</translation>
    </message>
    <message>
        <source>Goalkeepers (%1)</source>
        <translation>Porteros (%1)</translation>
    </message>
    <message>
        <source>Outfield players (%1)</source>
        <translation>Jugadores de campo (%1)</translation>
    </message>
    <message>
        <source>Club-grown</source>
        <translation>Formado en el club</translation>
    </message>
    <message>
        <source>Home-grown</source>
        <translation>Formado en el país</translation>
    </message>
    <message>
        <source>Non-HG</source>
        <translation>No formado en el país</translation>
    </message>
    <message>
        <source>Non-EU</source>
        <translation>Extracomunitario</translation>
    </message>
    <message>
        <source>Starting XI</source>
        <translation>Once inicial</translation>
    </message>
    <message>
        <source>B-team</source>
        <translation>Equipo B</translation>
    </message>
    <message>
        <source>Squad depth</source>
        <translation>Fondo de armario</translation>
    </message>
    <message>
        <source>Reserve</source>
        <translation>Reserva</translation>
    </message>
    <message>
        <source>✅ Register</source>
        <translation>✅ Inscribir</translation>
    </message>
    <message>
        <source>🆓 List B</source>
        <translation>🆓 Lista B</translation>
    </message>
    <message>
        <source>❌ Leave out</source>
        <translation>❌ Dejar fuera</translation>
    </message>
    <message>
        <source>Eligible without a slot on the squad list.</source>
        <translation>Puede jugar sin plaza en la lista de inscritos.</translation>
    </message>
    <message>
        <source>blocked</source>
        <translation>bloqueado</translation>
    </message>
    <message>
        <source>Marked as cannot be registered. Undo via right-click → Registration.</source>
        <translation>Marcado como no inscribible. Se deshace con clic derecho → Inscripción.</translation>
    </message>
    <message>
        <source>⚠️ no longer list B – needs a slot</source>
        <translation>⚠️ ya no es lista B: necesita plaza</translation>
    </message>
    <message>
        <source>⚠️ no longer %1 – needs a slot</source>
        <translation>⚠️ ya no es %1: necesita plaza</translation>
    </message>
    <message>
        <source>now list B</source>
        <translation>ahora lista B</translation>
    </message>
    <message>
        <source>now %1</source>
        <translation>ahora %1</translation>
    </message>
    <message>
        <source>%1 unclear</source>
        <translation>%1 sin aclarar</translation>
    </message>
    <message>
        <source>playing time promised</source>
        <translation>tiempo de juego prometido</translation>
    </message>
    <message>
        <source>&lt;b&gt;Squad list:&lt;/b&gt; %1 / %2</source>
        <translation>&lt;b&gt;Lista de inscritos:&lt;/b&gt; %1 / %2</translation>
    </message>
    <message>
        <source>Non-HG %1 / %2</source>
        <translation>No formados en el país %1 / %2</translation>
    </message>
    <message>
        <source>Home-grown %1</source>
        <translation>Formados en el país %1</translation>
    </message>
    <message>
        <source>Club-grown %1</source>
        <translation>Formados en el club %1</translation>
    </message>
    <message>
        <source>Goalkeepers %1 (min. %2)</source>
        <translation>Porteros %1 (mín. %2)</translation>
    </message>
    <message>
        <source>Non-EU %1 / %2</source>
        <translation>Extracomunitarios %1 / %2</translation>
    </message>
    <message>
        <source>Wages %1 / %2</source>
        <translation>Salarios %1 / %2</translation>
    </message>
    <message>
        <source>Wages %1</source>
        <translation>Salarios %1</translation>
    </message>
    <message>
        <source>&lt;b&gt;List B&lt;/b&gt; (no place needed): %1 players</source>
        <translation>&lt;b&gt;Lista B&lt;/b&gt; (sin necesidad de plaza): %1 jugadores</translation>
    </message>
    <message>
        <source>&lt;b&gt;%1&lt;/b&gt; (no place needed): %2 players</source>
        <translation>&lt;b&gt;%1&lt;/b&gt; (sin necesidad de plaza): %2 jugadores</translation>
    </message>
    <message>
        <source>No squad list saved yet — the ticks match the recommendation.</source>
        <translation>Todavía no hay lista de inscritos guardada; las marcas coinciden con la recomendación.</translation>
    </message>
    <message>
        <source>No squad list saved yet.</source>
        <translation>Todavía no hay lista de inscritos guardada.</translation>
    </message>
    <message>
        <source>Matches the saved squad list.</source>
        <translation>Coincide con la lista de inscritos guardada.</translation>
    </message>
    <message>
        <source>Unsaved changes compared with the saved list: &lt;b&gt;%1&lt;/b&gt; newly registered, &lt;b&gt;%2&lt;/b&gt; deregistered.</source>
        <translation>Cambios sin guardar respecto a la lista guardada: &lt;b&gt;%1&lt;/b&gt; inscritos nuevos, &lt;b&gt;%2&lt;/b&gt; dados de baja.</translation>
    </message>
    <message>
        <source>Recommended but not registered: %1</source>
        <translation>Recomendados pero no inscritos: %1</translation>
    </message>
    <message>
        <source>Registered but not recommended: %1</source>
        <translation>Inscritos pero no recomendados: %1</translation>
    </message>
    <message>
        <source>%1: avg. starting XI DWRS %2 → %3 (%4)</source>
        <translation>%1: DWRS medio del once inicial %2 → %3 (%4)</translation>
    </message>
    <message>
        <source>no loss</source>
        <translation>sin pérdida</translation>
    </message>
    <message>
        <source>Cost of registration (without rules → with squad list):</source>
        <translation>Coste de la inscripción (sin reglas → con lista de inscritos):</translation>
    </message>
    <message>
        <source>No favorite tactic set — ranking from &apos;%1&apos;. Set them under Settings → Club.</source>
        <translation>No hay táctica favorita; clasificación según &apos;%1&apos;. Elígela en Ajustes → Club.</translation>
    </message>
    <message>
        <source>Too many players registered: %1 (at most %2).</source>
        <translation>Demasiados jugadores inscritos: %1 (como máximo %2).</translation>
    </message>
    <message>
        <source>Too many non-home-grown players registered: %1 (at most %2).</source>
        <translation>Demasiados jugadores no formados en el país inscritos: %1 (como máximo %2).</translation>
    </message>
    <message>
        <source>Too many players who are not club-grown registered: %1 (at most %2).</source>
        <translation>Demasiados jugadores no formados en el club inscritos: %1 (como máximo %2).</translation>
    </message>
    <message>
        <source>Wage budget exceeded: %1 (at most %2).</source>
        <translation>Presupuesto salarial superado: %1 (como máximo %2).</translation>
    </message>
    <message>
        <source>Too many non-EU players registered: %1 (at most %2).</source>
        <translation>Demasiados extracomunitarios inscritos: %1 (como máximo %2).</translation>
    </message>
    <message>
        <source>Registered although below the minimum wage of %1: %2 players.</source>
        <translation>Inscritos aunque están por debajo del salario mínimo de %1: %2 jugadores.</translation>
    </message>
    <message>
        <source>the wage budget does not cover another player (%1 left).</source>
        <translation>el presupuesto salarial no alcanza para otro jugador (quedan %1).</translation>
    </message>
    <message>
        <source>only club-grown players may take them, and there are no more.</source>
        <translation>solo pueden ocuparlas jugadores formados en el club, y no hay más.</translation>
    </message>
    <message>
        <source>only home-grown players may take them, and there are no more.</source>
        <translation>solo pueden ocuparlas jugadores formados en el país, y no hay más.</translation>
    </message>
    <message>
        <source>only EU players could take them, and there are no more.</source>
        <translation>solo podrían ocuparlas jugadores de la UE, y no hay más.</translation>
    </message>
    <message>
        <source>there are no more players in the pool.</source>
        <translation>no hay más jugadores en el grupo.</translation>
    </message>
    <message>
        <source>%1 places stay empty: %2</source>
        <translation>%1 plazas quedan vacías: %2</translation>
    </message>
    <message>
        <source>%1 places are still free.</source>
        <translation>Todavía quedan %1 plazas libres.</translation>
    </message>
    <message>
        <source>Only %1 goalkeepers registered (wanted: %2).</source>
        <translation>Solo hay %1 porteros inscritos (deseados: %2).</translation>
    </message>
    <message>
        <source>U18 EU unclear (cut-off 1 January depending on birthday and in-game date, no EU nationality recognised, or age unknown), counts as needing a slot to be safe: %1. Set it via right-click → Registration.</source>
        <translation>Sub-18 UE sin aclarar (fecha límite 1 de enero según el cumpleaños y la fecha del juego, sin nacionalidad de la UE reconocida o edad desconocida); por seguridad cuenta como que necesita plaza: %1. Ajústalo con clic derecho → Inscripción.</translation>
    </message>
    <message>
        <source>U21 unclear (age 21 or unknown), counted as not U21 to be safe: %1. Set it via right-click → Registration.</source>
        <translation>Sub-21 sin aclarar (21 años o edad desconocida); por seguridad cuenta como no Sub-21: %1. Ajústalo con clic derecho → Inscripción.</translation>
    </message>
    <message>
        <source>Still on the saved list but no longer needs a slot or has left the squad — removed on saving: %1</source>
        <translation>Sigue en la lista guardada, pero ya no necesita plaza o ha dejado la plantilla; se quita al guardar: %1</translation>
    </message>
    <message>
        <source>The selection breaks the registration rules (see warnings). Save anyway?</source>
        <translation>La selección incumple las reglas de inscripción (ver avisos). ¿Guardar de todos modos?</translation>
    </message>
    <message>
        <source>The saved squad list is already up to date.</source>
        <translation>La lista de inscritos guardada ya está al día.</translation>
    </message>
    <message>
        <source>Squad list saved (%1 players).</source>
        <translation>Lista de inscritos guardada (%1 jugadores).</translation>
    </message>
    <message>
        <source>&lt;b&gt;Needs a slot now&lt;/b&gt; (no longer %1): %2</source>
        <translation>&lt;b&gt;Ahora necesita plaza&lt;/b&gt; (ya no es %1): %2</translation>
    </message>
    <message>
        <source>Not eligible without a tick: register and drop someone else instead, or leave out on purpose.</source>
        <translation>Sin marca no puede jugar: inscríbelo y deja fuera a otro, o déjalo fuera a propósito.</translation>
    </message>
    <message>
        <source>&lt;b&gt;Now eligible without a slot&lt;/b&gt; (%1): %2 — this frees up slots.</source>
        <translation>&lt;b&gt;Ahora puede jugar sin plaza&lt;/b&gt; (%1): %2; esto libera plazas.</translation>
    </message>
    <message>
        <source>The recommendation already accounts for this. Where tick and recommendation differ, the recommendation is marked orange in the table.</source>
        <translation>La recomendación ya lo tiene en cuenta. Donde la marca y la recomendación difieren, la recomendación aparece en naranja en la tabla.</translation>
    </message>
    <message>
        <source>🔔 &lt;b&gt;Changed since the last save&lt;/b&gt;</source>
        <translation>🔔 &lt;b&gt;Cambios desde el último guardado&lt;/b&gt;</translation>
    </message>
    <message>
        <source>Registered, but not recommended</source>
        <translation>Inscrito, pero no recomendado</translation>
    </message>
    <message>
        <source>Recommended, but not registered</source>
        <translation>Recomendado, pero no inscrito</translation>
    </message>
</context>
<context>
    <name>fm::RoleAnalysisPage</name>
    <message>
        <source>Role Coverage</source>
        <translation>Cobertura de roles</translation>
    </message>
    <message>
        <source>Role:</source>
        <translation>Rol:</translation>
    </message>
    <message>
        <source>My Club</source>
        <translation>Mi club</translation>
    </message>
    <message>
        <source>Second Team</source>
        <translation>Filial</translation>
    </message>
    <message>
        <source>Scouted Players</source>
        <translation>Jugadores ojeados</translation>
    </message>
    <message>
        <source>Scouted</source>
        <translation>Ojeados</translation>
    </message>
    <message>
        <source>Scouting by Role</source>
        <translation>Ojeo por rol</translation>
    </message>
    <message>
        <source>Name</source>
        <translation>Nombre</translation>
    </message>
    <message>
        <source>Age</source>
        <translation>Edad</translation>
    </message>
    <message>
        <source>Position</source>
        <translation>Posición</translation>
    </message>
    <message>
        <source>Personality</source>
        <translation>Personalidad</translation>
    </message>
    <message>
        <source>Left Foot</source>
        <translation>Pierna izquierda</translation>
    </message>
    <message>
        <source>Right Foot</source>
        <translation>Pierna derecha</translation>
    </message>
    <message>
        <source>Height</source>
        <translation>Altura</translation>
    </message>
    <message>
        <source>Club</source>
        <translation>Club</translation>
    </message>
    <message>
        <source>Market Value</source>
        <translation>Valor de mercado</translation>
    </message>
    <message>
        <source>DWRS (absolute)</source>
        <translation>DWRS (absoluto)</translation>
    </message>
    <message>
        <source>DWRS</source>
        <translation>DWRS</translation>
    </message>
    <message>
        <source>%1 (%2)</source>
        <translation>%1 (%2)</translation>
    </message>
    <message>
        <source>%1</source>
        <translation>%1</translation>
    </message>
    <message>
        <source>Strengths and weaknesses as %1</source>
        <translation>Puntos fuertes y débiles como %1</translation>
    </message>
    <message>
        <source>No players with this role in the selected pool.</source>
        <translation>No hay jugadores con este rol en el grupo seleccionado.</translation>
    </message>
    <message>
        <source>Strengths</source>
        <translation>Puntos fuertes</translation>
    </message>
    <message>
        <source>No outstanding strengths for this role.</source>
        <translation>Sin puntos fuertes destacados para este rol.</translation>
    </message>
    <message>
        <source>Weaknesses</source>
        <translation>Puntos débiles</translation>
    </message>
    <message>
        <source>No notable weaknesses for this role.</source>
        <translation>Sin puntos débiles notables para este rol.</translation>
    </message>
</context>
<context>
    <name>fm::RolePhaseSwitch</name>
    <message>
        <source>In possession</source>
        <translation>Con posesión</translation>
    </message>
    <message>
        <source>Show roles in possession (IP)</source>
        <translation>Mostrar roles con posesión (CP)</translation>
    </message>
    <message>
        <source>Out of possession</source>
        <translation>Sin posesión</translation>
    </message>
    <message>
        <source>Show roles out of possession (OOP)</source>
        <translation>Mostrar roles sin posesión (SP)</translation>
    </message>
</context>
<context>
    <name>fm::ScoutRequirementsBar</name>
    <message>
        <source>🧩 Requirements (a candidate must meet all of them)</source>
        <translation>🧩 Requisitos (un candidato debe cumplirlos todos)</translation>
    </message>
    <message>
        <source>None. Pick a position, a role or both and add them. Several requirements apply together; the DWRS range above applies to every role. Start a bridge search by right-clicking a place in Best XI.</source>
        <translation>Ninguno. Elige una posición, un rol o ambos y añádelos. Varios requisitos se aplican a la vez; el rango DWRS de arriba se aplica a cada rol. Inicia una búsqueda de enlace con clic derecho sobre un puesto en el Mejor XI.</translation>
    </message>
    <message>
        <source>Position:</source>
        <translation>Posición:</translation>
    </message>
    <message>
        <source>Role:</source>
        <translation>Rol:</translation>
    </message>
    <message>
        <source>+ Add</source>
        <translation>+ Añadir</translation>
    </message>
    <message>
        <source>Position and role together: the player needs the position and the role. Only one of them: only that counts.</source>
        <translation>Posición y rol juntos: el jugador necesita la posición y el rol. Solo uno de ellos: solo cuenta ese.</translation>
    </message>
    <message>
        <source>Remove all</source>
        <translation>Quitar todos</translation>
    </message>
    <message>
        <source>any</source>
        <translation>cualquiera</translation>
    </message>
    <message>
        <source>Role %1</source>
        <translation>Rol %1</translation>
    </message>
    <message>
        <source>Position %1</source>
        <translation>Posición %1</translation>
    </message>
    <message>
        <source>Bridge: in possession %1 + out of possession %2</source>
        <translation>Enlace: con posesión %1 + sin posesión %2</translation>
    </message>
    <message>
        <source>Remove requirement</source>
        <translation>Quitar requisito</translation>
    </message>
</context>
<context>
    <name>fm::SettingsPage</name>
    <message>
        <source>Explanation</source>
        <translation>Explicación</translation>
    </message>
    <message>
        <source>Settings</source>
        <translation>Ajustes</translation>
    </message>
    <message>
        <source>Save</source>
        <comment>save game</comment>
        <translation>Guardar</translation>
    </message>
    <message>
        <source>Club</source>
        <translation>Club</translation>
    </message>
    <message>
        <source>National Team</source>
        <translation>Selección nacional</translation>
    </message>
    <message>
        <source>Squad Registration</source>
        <translation>Inscripción de la plantilla</translation>
    </message>
    <message>
        <source>Data</source>
        <translation>Datos</translation>
    </message>
    <message>
        <source>Import</source>
        <translation>Importación</translation>
    </message>
    <message>
        <source>History and data freshness</source>
        <translation>Historial y actualidad de los datos</translation>
    </message>
    <message>
        <source>Portraits and crests</source>
        <translation>Retratos y escudos</translation>
    </message>
    <message>
        <source>Calculation</source>
        <translation>Cálculo</translation>
    </message>
    <message>
        <source>DWRS Rating</source>
        <translation>Valoración DWRS</translation>
    </message>
    <message>
        <source>Squad and analysis</source>
        <translation>Plantilla y análisis</translation>
    </message>
    <message>
        <source>Personalities</source>
        <translation>Personalidades</translation>
    </message>
    <message>
        <source>Training</source>
        <translation>Entrenamiento</translation>
    </message>
    <message>
        <source>Program</source>
        <translation>Programa</translation>
    </message>
    <message>
        <source>Appearance</source>
        <translation>Apariencia</translation>
    </message>
    <message>
        <source>DWRS colours</source>
        <translation>Colores DWRS</translation>
    </message>
    <message>
        <source>Saves</source>
        <translation>Partidas</translation>
    </message>
    <message>
        <source>Discard</source>
        <translation>Descartar</translation>
    </message>
    <message>
        <source>Resets all unsaved changes on this page.</source>
        <translation>Restablece todos los cambios sin guardar de esta página.</translation>
    </message>
    <message>
        <source>Save</source>
        <translation>Guardar</translation>
    </message>
    <message>
        <source>Your club in this save: name and logo for the window header, the second team and the favorite tactics.</source>
        <translation>Tu club en esta partida: nombre y escudo para la cabecera de la ventana, la filial y las tácticas favoritas.</translation>
    </message>
    <message>
        <source>As it should appear in the header</source>
        <translation>Tal como debe aparecer en la cabecera</translation>
    </message>
    <message>
        <source>My club</source>
        <translation>Mi club</translation>
    </message>
    <message>
        <source>Second team</source>
        <translation>Filial</translation>
    </message>
    <message>
        <source>Full club name</source>
        <translation>Nombre completo del club</translation>
    </message>
    <message>
        <source>Stadium</source>
        <translation>Estadio</translation>
    </message>
    <message>
        <source>Club country</source>
        <translation>País del club</translation>
    </message>
    <message>
        <source>My club and second team come from the imported players. The second team (for example the reserves or U23) counts as part of your own squad, for loans and the youth XI, for instance. Club name and stadium appear in the window header. The club country is the three-letter nation code from the game; it drives the domestic filter in scouting.</source>
        <translation>Mi club y la filial salen de los jugadores importados. La filial (por ejemplo el equipo reserva o el Sub-23) cuenta como parte de tu propia plantilla, por ejemplo para las cesiones y el XI juvenil. El nombre del club y el estadio aparecen en la cabecera de la ventana. El país del club es el código de nación de tres letras del juego; controla el filtro nacional del ojeo.</translation>
    </message>
    <message>
        <source>Club logo</source>
        <translation>Escudo del club</translation>
    </message>
    <message>
        <source>Shown in the window header and on the start screen. Applied immediately.</source>
        <translation>Se muestra en la cabecera de la ventana y en la pantalla de inicio. Se aplica al instante.</translation>
    </message>
    <message>
        <source>Choose image …</source>
        <translation>Elegir imagen …</translation>
    </message>
    <message>
        <source>Remove</source>
        <translation>Quitar</translation>
    </message>
    <message>
        <source>Favourite Tactics</source>
        <translation>Tácticas favoritas</translation>
    </message>
    <message>
        <source>Primary tactic</source>
        <translation>Táctica principal</translation>
    </message>
    <message>
        <source>Secondary tactic</source>
        <translation>Táctica secundaria</translation>
    </message>
    <message>
        <source>The favorite tactics are preselected on Overview, Lineup, Squad and Transfers. The primary one sets the roles on the Development page.</source>
        <translation>Las tácticas favoritas aparecen preseleccionadas en Resumen, Alineación, Plantilla y Traspasos. La principal fija los roles en la página de Progresión.</translation>
    </message>
    <message>
        <source>Entering a team name turns on national team management.</source>
        <translation>Al introducir un nombre de equipo se activa la gestión de la selección nacional.</translation>
    </message>
    <message>
        <source>e.g. National team U21</source>
        <translation>p. ej., Selección Sub-21</translation>
    </message>
    <message>
        <source>99 = no age limit (senior national team); e.g. 21 for U21.</source>
        <translation>99 = sin límite de edad (selección absoluta); p. ej., 21 para la Sub-21.</translation>
    </message>
    <message>
        <source>Team name</source>
        <translation>Nombre del equipo</translation>
    </message>
    <message>
        <source>Country code</source>
        <translation>Código de país</translation>
    </message>
    <message>
        <source>Age limit</source>
        <translation>Límite de edad</translation>
    </message>
    <message>
        <source>99 = none</source>
        <translation>99 = ninguno</translation>
    </message>
    <message>
        <source>Flag</source>
        <translation>Bandera</translation>
    </message>
    <message>
        <source>Shown in the window header while you manage the national team. Applied immediately.</source>
        <translation>Se muestra en la cabecera de la ventana mientras diriges la selección. Se aplica al instante.</translation>
    </message>
    <message>
        <source>Rules the registration assistant checks the squad list against. Wage budget and minimum wage are set directly on the Squad Registration page.</source>
        <translation>Reglas con las que el asistente de inscripción comprueba la lista de inscritos. El presupuesto salarial y el salario mínimo se fijan directamente en la página Inscripción de la plantilla.</translation>
    </message>
    <message>
        <source>No registration rules are available for this Football Manager version.</source>
        <translation>No hay reglas de inscripción disponibles para esta versión de Football Manager.</translation>
    </message>
    <message>
        <source>Registration rules</source>
        <translation>Reglas de inscripción</translation>
    </message>
    <message>
        <source>Champions League / Europa League / Conference League</source>
        <translation>Champions League / Europa League / Conference League</translation>
    </message>
    <message>
        <source>No rule requires it, but registering fewer than two goalkeepers is risky.</source>
        <translation>Ninguna regla lo exige, pero inscribir a menos de dos porteros es arriesgado.</translation>
    </message>
    <message>
        <source>League</source>
        <translation>Liga</translation>
    </message>
    <message>
        <source>European cups</source>
        <translation>Copas europeas</translation>
    </message>
    <message>
        <source>Minimum goalkeepers</source>
        <translation>Porteros mínimos</translation>
    </message>
    <message>
        <source>Enables the home-grown / club-grown / U21 markings (edit player, right-click → Registration) and the registration assistant as soon as a competition requires a squad list. &apos;Default&apos; and leagues with 99 places (Bundesliga, Ligue 1, Austria) have no restriction: every player may play there. Checked are squad size and players trained in the country and at the club; the analyzer does not check limits for foreign or non-EU players. &apos;Default&apos; applies to every league whose rules are not stored yet. How to request more leagues is described in the README.</source>
        <translation>Activa las marcas de formado en el país / formado en el club / Sub-21 (editar jugador, clic derecho → Inscripción) y el asistente de inscripción en cuanto una competición exige una lista de inscritos. &apos;Predeterminado&apos; y las ligas con 99 plazas (Bundesliga, Ligue 1, Austria) no tienen restricción: allí puede jugar cualquier jugador. Se comprueban el tamaño de la plantilla y los jugadores formados en el país y en el club; el analizador no comprueba límites de extranjeros ni de extracomunitarios. &apos;Predeterminado&apos; se aplica a toda liga cuyas reglas aún no estén guardadas. En el README se explica cómo solicitar más ligas.</translation>
    </message>
    <message>
        <source>Where player data comes from and how it is read.</source>
        <translation>De dónde vienen los datos de los jugadores y cómo se leen.</translation>
    </message>
    <message>
        <source>Football Manager Version</source>
        <translation>Versión de Football Manager</translation>
    </message>
    <message>
        <source>%1 (not yet supported)</source>
        <translation>%1 (aún no compatible)</translation>
    </message>
    <message>
        <source>Version of this save</source>
        <translation>Versión de esta partida</translation>
    </message>
    <message>
        <source>Determines how the player attributes are read from the export, which roles and tactics apply and how the attributes are weighted. The version is chosen when a save is created and is fixed as soon as it contains players. Football Manager 2024 and 2027 are supported.</source>
        <translation>Determina cómo se leen los atributos de los jugadores de la exportación, qué roles y tácticas se aplican y cómo se ponderan los atributos. La versión se elige al crear una partida y queda fijada en cuanto contiene jugadores. Son compatibles Football Manager 2024 y 2027.</translation>
    </message>
    <message>
        <source>HTML/CSV export</source>
        <translation>Exportación HTML/CSV</translation>
    </message>
    <message>
        <source>Browse …</source>
        <translation>Examinar …</translation>
    </message>
    <message>
        <source>Open</source>
        <translation>Abrir</translation>
    </message>
    <message>
        <source>Open folder in the file manager</source>
        <translation>Abrir carpeta en el explorador de archivos</translation>
    </message>
    <message>
        <source>Default folder</source>
        <translation>Carpeta predeterminada</translation>
    </message>
    <message>
        <source>Start folder of the file dialog when uploading HTML and CSV exports. Empty = automatic: the game folder of the Football Manager version under &apos;Sports Interactive&apos; in the current user&apos;s Documents folder (if it exists).</source>
        <translation>Carpeta inicial del diálogo de archivos al cargar exportaciones HTML y CSV. Vacío = automático: la carpeta del juego de la versión de Football Manager en &apos;Sports Interactive&apos; dentro de la carpeta Documentos del usuario actual (si existe).</translation>
    </message>
    <message>
        <source>Automatic (from the column headers)</source>
        <translation>Automático (por las cabeceras de columna)</translation>
    </message>
    <message>
        <source>Game language</source>
        <translation>Idioma del juego</translation>
    </message>
    <message>
        <source>The language Football Manager runs in. The game writes column headers and values such as positions or foot strength in this language. It can differ from the language of the analyzer. Automatic recognises the language by the column headers; if the headers don&apos;t tell, English is assumed. Saves (.fm) don&apos;t depend on the language.</source>
        <translation>El idioma en el que se ejecuta Football Manager. El juego escribe en este idioma las cabeceras de columna y valores como las posiciones o la calidad de las piernas. Puede ser distinto del idioma del analizador. Automático reconoce el idioma por las cabeceras de columna; si las cabeceras no lo aclaran, se supone inglés. Las partidas (.fm) no dependen del idioma.</translation>
    </message>
    <message>
        <source>Choose default folder for HTML/CSV import</source>
        <translation>Elegir carpeta predeterminada para la importación HTML/CSV</translation>
    </message>
    <message>
        <source>The folder %1 could not be created.</source>
        <translation>No se pudo crear la carpeta %1.</translation>
    </message>
    <message>
        <source>No file could be copied to %1.</source>
        <translation>No se pudo copiar ningún archivo a %1.</translation>
    </message>
    <message numerus="yes">
        <source>%n files copied to %1:
%2</source>
        <translation>
            <numerusform>%n archivo copiado a %1:
%2</numerusform>
            <numerusform>%n archivos copiados a %1:
%2</numerusform>
        </translation>
    </message>
    <message>
        <source>Football Manager 27</source>
        <translation>Football Manager 27</translation>
    </message>
    <message>
        <source>Game files for Football Manager 27.</source>
        <translation>Archivos del juego para Football Manager 27.</translation>
    </message>
    <message>
        <source>Install views</source>
        <translation>Instalar vistas</translation>
    </message>
    <message>
        <source>Install sample tactics</source>
        <translation>Instalar tácticas de ejemplo</translation>
    </message>
    <message>
        <source>Game files</source>
        <translation>Archivos del juego</translation>
    </message>
    <message>
        <source>Views: copies the bundled views (squad, player database, shortlist) into the &apos;views&apos; folder of Football Manager 27. In the game you load them from the list&apos;s views menu. Existing files with the same name are replaced, other views stay untouched.

Sample tactics: copies the two bundled sample tactics (Control Press · 4-2-3-1 and Counter Surge · 3-4-2-1) as game files into the &apos;tactics&apos; folder of Football Manager 27. In the game you load them in the tactics view via loading a tactic. They are already built into the analyzer; you create your own tactics in the tactic editor or import them.</source>
        <translation>Vistas: copia las vistas incluidas (plantilla, base de datos de jugadores, preselección) en la carpeta &apos;views&apos; de Football Manager 27. En el juego las cargas desde el menú de vistas de la lista. Los archivos existentes con el mismo nombre se reemplazan; las demás vistas no se tocan.

Tácticas de ejemplo: copia las dos tácticas de ejemplo incluidas (Control Press · 4-2-3-1 y Counter Surge · 3-4-2-1) como archivos del juego en la carpeta &apos;tactics&apos; de Football Manager 27. En el juego las cargas en la vista de tácticas con la opción de cargar táctica. Ya están integradas en el analizador; tus propias tácticas las creas en el editor de tácticas o las importas.</translation>
    </message>
    <message>
        <source>FM27 views</source>
        <translation>Vistas de FM27</translation>
    </message>
    <message>
        <source>FM27 tactics</source>
        <translation>Tácticas de FM27</translation>
    </message>
    <message>
        <source>Attribute masking as in the game</source>
        <translation>Ocultar atributos como en el juego</translation>
    </message>
    <message>
        <source>Reading a save</source>
        <translation>Lectura de una partida</translation>
    </message>
    <message>
        <source>Follow save live</source>
        <translation>Seguir la partida en directo</translation>
    </message>
    <message>
        <source>Follow live</source>
        <translation>Seguir en directo</translation>
    </message>
    <message>
        <source>Choose an FM27 save (.fm)</source>
        <translation>Elige una partida de FM27 (.fm)</translation>
    </message>
    <message>
        <source>Save file</source>
        <translation>Archivo de partida</translation>
    </message>
    <message>
        <source>While the Analyzer is open, it reads this save again automatically as soon as the game has saved it, autosaves included. It always takes the newest file of the career, including the versions “(v02)”, “(v03)”. If you save under a new name in the game, choose the new file here.</source>
        <translation>Mientras el analizador está abierto, vuelve a leer esta partida automáticamente en cuanto el juego la ha guardado, autoguardados incluidos. Siempre toma el archivo más reciente de la carrera, incluidas las versiones “(v02)”, “(v03)”. Si en el juego guardas con otro nombre, elige aquí el archivo nuevo.</translation>
    </message>
    <message>
        <source>Choose FM27 save</source>
        <translation>Elegir partida de FM27</translation>
    </message>
    <message>
        <source>FM27 saves (*.fm);;All files (*)</source>
        <translation>Partidas de FM27 (*.fm);;Todos los archivos (*)</translation>
    </message>
    <message>
        <source>What the analyzer keeps over time and when players count as outdated.</source>
        <translation>Qué guarda el analizador a lo largo del tiempo y cuándo los jugadores cuentan como desactualizados.</translation>
    </message>
    <message>
        <source>Player history</source>
        <translation>Historial de jugadores</translation>
    </message>
    <message>
        <source>Keep history for all players</source>
        <translation>Guardar historial de todos los jugadores</translation>
    </message>
    <message>
        <source>Scope</source>
        <translation>Alcance</translation>
    </message>
    <message>
        <source>When an FM27 save is read in, the analyzer keeps one state per in-game month of the attributes, average rating, value and wage, but only when something changed. Unticked, this applies to your squad, the second team, the shortlist, the national squad and players from your scouting. Ticked, to every player read in; the database grows considerably. The current season and the two before it stay monthly; older seasons are condensed to their end-of-season state.</source>
        <translation>Al leer una partida de FM27, el analizador guarda un estado por mes del juego de los atributos, la calificación media, el valor y el salario, pero solo si algo cambió. Sin marcar, se aplica a tu plantilla, la filial, la preselección, la convocatoria de la selección y los jugadores de tu ojeo. Marcado, a todos los jugadores leídos; la base de datos crece considerablemente. La temporada actual y las dos anteriores se mantienen mensuales; las temporadas más antiguas se condensan en su estado de final de temporada.</translation>
    </message>
    <message>
        <source>Season start</source>
        <translation>Inicio de temporada</translation>
    </message>
    <message>
        <source>From this day on the history counts a new season, for example for the season shown on the overview and when condensing old seasons. 1 July fits most European leagues; for leagues that play in the calendar year, use 1 January.</source>
        <translation>A partir de este día el historial cuenta una nueva temporada, por ejemplo para la temporada que se muestra en el resumen y al condensar temporadas antiguas. El 1 de julio encaja con la mayoría de las ligas europeas; para ligas que se juegan en el año natural, usa el 1 de enero.</translation>
    </message>
    <message>
        <source>Data freshness</source>
        <translation>Actualidad de los datos</translation>
    </message>
    <message>
        <source>Outdated after missed full exports (Y)</source>
        <translation>Desactualizado tras exportaciones completas perdidas (Y)</translation>
    </message>
    <message>
        <source>Retired from age (X)</source>
        <translation>Retirado a partir de la edad (X)</translation>
    </message>
    <message>
        <source>An import with at least a quarter as many players as the last full export counts as a full export itself. Smaller exports (squad, shortlist, scouting) only refresh their own players. Anyone missing from the last Y full exports counts as stale and is hidden from matrices, suggestions and pools, except players of your club and the shortlist. If they are also at least X years old, they are shown as Retired.</source>
        <translation>Una importación con al menos una cuarta parte de los jugadores de la última exportación completa cuenta también como exportación completa. Las exportaciones más pequeñas (plantilla, preselección, ojeo) solo actualizan a sus propios jugadores. Quien falte en las últimas Y exportaciones completas cuenta como desactualizado y se oculta de matrices, sugerencias y grupos, excepto los jugadores de tu club y de la preselección. Si además tiene al menos X años, se muestra como Retired.</translation>
    </message>
    <message>
        <source>Optional: player faces and club logos from installed graphics packs. Without this setting nothing changes.</source>
        <translation>Opcional: caras de jugadores y escudos de clubes de packs gráficos instalados. Sin este ajuste no cambia nada.</translation>
    </message>
    <message>
        <source>Graphics folder</source>
        <translation>Carpeta de gráficos</translation>
    </message>
    <message>
        <source>Use portraits and crests from the graphics folder</source>
        <translation>Usar retratos y escudos de la carpeta de gráficos</translation>
    </message>
    <message>
        <source>Only useful if you have installed graphics packs (player faces, club logos) for Football Manager. The analyzer reads the mappings from the packs&apos; config.xml files and shows portraits by player ID and crests by club ID. Nothing in the graphics folder is changed.</source>
        <translation>Solo es útil si has instalado packs gráficos (caras de jugadores, escudos de clubes) para Football Manager. El analizador lee las asignaciones de los archivos config.xml de los packs y muestra los retratos por ID de jugador y los escudos por ID de club. No se modifica nada en la carpeta de gráficos.</translation>
    </message>
    <message>
        <source>Rescan</source>
        <translation>Volver a escanear</translation>
    </message>
    <message>
        <source>Reads the folder again, e.g. after installing a new graphics pack.</source>
        <translation>Vuelve a leer la carpeta, p. ej., tras instalar un nuevo pack gráfico.</translation>
    </message>
    <message>
        <source>Folder</source>
        <translation>Carpeta</translation>
    </message>
    <message>
        <source>Choose crest …</source>
        <translation>Elegir escudo …</translation>
    </message>
    <message>
        <source>Club ID of my club</source>
        <translation>ID de club de mi club</translation>
    </message>
    <message>
        <source>Exports contain no club IDs. Enter your club&apos;s ID or pick its crest in the logo pack (the number in the file name, e.g. 1234_club.png, is the ID). A club logo you chose yourself (Club page) takes precedence.</source>
        <translation>Las exportaciones no contienen IDs de club. Introduce la ID de tu club o elige su escudo en el pack de logotipos (el número del nombre del archivo, p. ej., 1234_club.png, es la ID). Un escudo del club que hayas elegido tú (página Club) tiene prioridad.</translation>
    </message>
    <message>
        <source>Choose graphics folder</source>
        <translation>Elegir carpeta de gráficos</translation>
    </message>
    <message>
        <source>Choose your club&apos;s crest</source>
        <translation>Elige el escudo de tu club</translation>
    </message>
    <message>
        <source>Images (*.png *.jpg *.jpeg);;All files (*)</source>
        <translation>Imágenes (*.png *.jpg *.jpeg);;Todos los archivos (*)</translation>
    </message>
    <message>
        <source>Club ID</source>
        <translation>ID de club</translation>
    </message>
    <message>
        <source>The file name contains no club ID. Please enter the ID by hand or choose the image as club logo on the Club page.</source>
        <translation>El nombre del archivo no contiene ninguna ID de club. Introduce la ID a mano o elige la imagen como escudo del club en la página Club.</translation>
    </message>
    <message>
        <source>A rating profile defines how attributes enter the DWRS rating. Each save uses exactly one profile.</source>
        <translation>Un perfil de valoración define cómo entran los atributos en la valoración DWRS. Cada partida usa exactamente un perfil.</translation>
    </message>
    <message>
        <source>This save&apos;s profile</source>
        <translation>Perfil de esta partida</translation>
    </message>
    <message>
        <source>Switching the profile recalculates all ratings of the save in the background. The history shows the switch as a marker; no development is calculated across it. Older ratings stay stored unchanged.</source>
        <translation>Cambiar el perfil recalcula en segundo plano todas las valoraciones de la partida. El historial muestra el cambio con una marca; no se calcula evolución a través de él. Las valoraciones anteriores se conservan sin cambios.</translation>
    </message>
    <message>
        <source>Rating profiles</source>
        <translation>Perfiles de valoración</translation>
    </message>
    <message>
        <source>Edit drafts, save and exchange profiles.</source>
        <translation>Edita borradores, guarda e intercambia perfiles.</translation>
    </message>
    <message>
        <source>The built-in profiles could not be loaded.</source>
        <translation>No se pudieron cargar los perfiles integrados.</translation>
    </message>
    <message>
        <source>Rating profile</source>
        <translation>Perfil de valoración</translation>
    </message>
    <message>
        <source>Outfield players</source>
        <translation>Jugadores de campo</translation>
    </message>
    <message>
        <source>Goalkeepers</source>
        <translation>Porteros</translation>
    </message>
    <message>
        <source>Role Multipliers</source>
        <translation>Multiplicadores de rol</translation>
    </message>
    <message>
        <source>Key attributes</source>
        <translation>Atributos clave</translation>
    </message>
    <message>
        <source>Preferred attributes</source>
        <translation>Atributos preferidos</translation>
    </message>
    <message>
        <source>Playing time weights</source>
        <translation>Pesos del tiempo de juego</translation>
    </message>
    <message>
        <source>Weight per agreed playing time.</source>
        <translation>Peso por minutos acordados.</translation>
    </message>
    <message>
        <source>Recalculation</source>
        <translation>Recálculo</translation>
    </message>
    <message>
        <source>Recalculate all ratings</source>
        <translation>Recalcular todas las valoraciones</translation>
    </message>
    <message>
        <source>Recalculates the ratings of all players in the active save with this save&apos;s profile. Unsaved changes on this page are not taken into account.</source>
        <translation>Recalcula las valoraciones de todos los jugadores de la partida activa con el perfil de esta partida. Los cambios sin guardar de esta página no se tienen en cuenta.</translation>
    </message>
    <message>
        <source>Classification for talent score, analysis and filters, for this save&apos;s FM version.</source>
        <translation>Clasificación para la puntuación de talento, el análisis y los filtros, para la versión de FM de esta partida.</translation>
    </message>
    <message>
        <source>Personality</source>
        <translation>Personalidad</translation>
    </message>
    <message>
        <source>Restore standard</source>
        <translation>Restaurar estándar</translation>
    </message>
    <message>
        <source>Good</source>
        <translation>Buena</translation>
    </message>
    <message>
        <source>Neutral</source>
        <translation>Neutral</translation>
    </message>
    <message>
        <source>Bad</source>
        <translation>Mala</translation>
    </message>
    <message>
        <source>Classification</source>
        <translation>Clasificación</translation>
    </message>
    <message>
        <source>Thresholds for lineup, youth, loans and the gap analysis.</source>
        <translation>Umbrales para la alineación, los juveniles, las cesiones y el análisis de huecos.</translation>
    </message>
    <message>
        <source>Lineup</source>
        <translation>Alineación</translation>
    </message>
    <message>
        <source>Natural position bonus</source>
        <translation>Bonificación por posición natural</translation>
    </message>
    <message>
        <source>In-possession share (FM27+)</source>
        <translation>Parte con posesión (FM27+)</translation>
    </message>
    <message>
        <source>From FM27 every tactic has one line-up in possession and one out of possession. A player&apos;s value is this share of the role in possession plus the rest of the role out of possession. Default 50 %.</source>
        <translation>Desde FM27 cada táctica tiene una alineación con posesión y otra sin posesión. El valor de un jugador es esta parte del rol con posesión más el resto del rol sin posesión. Por defecto 50 %.</translation>
    </message>
    <message>
        <source>DWRS allowance for shorter paths</source>
        <translation>Margen DWRS para recorridos más cortos</translation>
    </message>
    <message>
        <source>Maximum loss for the whole eleven compared with the original assignment. Also applies to the weighted selection score. 0 allows ties only. Within the allowance, manual side preferences come first, then short paths. The selected players stay the same.</source>
        <translation>Pérdida máxima de todo el once respecto a la asignación original. También se aplica a la puntuación de selección ponderada. 0 solo permite empates. Dentro del margen, primero van las preferencias de banda manuales y luego los recorridos cortos. Los jugadores seleccionados siguen siendo los mismos.</translation>
    </message>
    <message>
        <source>Factor for a foreign position (FM27 and later)</source>
        <translation>Factor para una demarcación ajena (desde FM27)</translation>
    </message>
    <message>
        <source>Applies when you read an FM27 save (.fm). When on, your squad, very well-known players and well-scouted players are exact; everyone else comes with ranges the analyzer makes itself. When off, all values are exact. Ability and potential are never read.</source>
        <translation>Se aplica al leer una partida de FM27 (.fm). Si está activado, tu plantilla, los jugadores muy conocidos y los jugadores bien ojeados son exactos; todos los demás llegan con rangos que crea el propio analizador. Si está desactivado, todos los valores son exactos. La calidad y el potencial nunca se leen.</translation>
    </message>
    <message>
        <source>Also read hidden attributes</source>
        <translation>Leer también los atributos ocultos</translation>
    </message>
    <message>
        <source>Hidden attributes</source>
        <translation>Atributos ocultos</translation>
    </message>
    <message>
        <source>Off by default. The game keeps these values hidden: %1. When on, the next read of an FM27 save (.fm) imports them exactly for every player, and DWRS rating profiles can weight them (weight 0 until you change it). This shows more than the game does. When off, they are deleted from this save&apos;s data.</source>
        <translation>Desactivado por defecto. El juego mantiene ocultos estos valores: %1. Si lo activas, la próxima lectura de una partida de FM27 (.fm) los importa exactos para cada jugador, y los perfiles de valoración DWRS pueden ponderarlos (peso 0 hasta que lo cambies). Así ves más de lo que muestra el juego. Si lo desactivas, se borran de los datos de esta partida.</translation>
    </message>
    <message>
        <source>Position familiarity: full value from</source>
        <translation>Familiaridad con la demarcación: valor completo desde</translation>
    </message>
    <message>
        <source>Curve shape</source>
        <translation>Forma de la curva</translation>
    </message>
    <message>
        <source>Preview</source>
        <translation>Vista previa</translation>
    </message>
    <message>
        <source>For data without familiarity values (exports): if a player lacks the position for a place, he can still stand in there so that no place stays empty. His value on that place is multiplied by this factor. 0 turns this off. Goalkeepers stay in goal. Default 0.80.</source>
        <translation>Para datos sin valores de familiaridad (exportaciones): si a un jugador le falta la demarcación de un puesto, puede cubrirlo igualmente para que ningún puesto quede vacío. Su valor en ese puesto se multiplica por este factor. 0 lo desactiva. Los porteros se quedan en la portería. Por defecto 0,80.</translation>
    </message>
    <message>
        <source>Max. roles per depth player</source>
        <translation>Máx. roles por jugador de fondo de armario</translation>
    </message>
    <message>
        <source>Youth and loans</source>
        <translation>Juveniles y cesiones</translation>
    </message>
    <message>
        <source>Youth: outfield players up to age</source>
        <translation>Juveniles: jugadores de campo hasta la edad</translation>
    </message>
    <message>
        <source>Youth: goalkeepers up to age</source>
        <translation>Juveniles: porteros hasta la edad</translation>
    </message>
    <message>
        <source>Min. talent score for loan</source>
        <translation>Puntuación de talento mín. para cesión</translation>
    </message>
    <message>
        <source>Minimum age for loan</source>
        <translation>Edad mínima para cesión</translation>
    </message>
    <message>
        <source>Youth XI loan only above age</source>
        <translation>Cesión del XI juvenil solo a partir de la edad</translation>
    </message>
    <message>
        <source>Gap Analysis</source>
        <translation>Análisis de huecos</translation>
    </message>
    <message>
        <source>Displacement threshold</source>
        <translation>Umbral de desplazamiento</translation>
    </message>
    <message>
        <source>Dropoff threshold</source>
        <translation>Umbral de caída</translation>
    </message>
    <message>
        <source>Wrong side penalty</source>
        <translation>Penalización por banda equivocada</translation>
    </message>
    <message>
        <source>Which attributes train up to which age and how strongly. Drives the training recommendation.</source>
        <translation>Qué atributos se entrenan hasta qué edad y con qué intensidad. Determina la recomendación de entrenamiento.</translation>
    </message>
    <message>
        <source>Training profile</source>
        <translation>Perfil de entrenamiento</translation>
    </message>
    <message>
        <source>A band groups attributes that develop alike. Up to “fully trainable until” training works fully, then its effect drops linearly until “locked from”; “always” means never locked. The weight strengthens or weakens a band in the recommendation. Bands marked “Mentoring only” only appear as a mentoring note. Attributes without a band are not recommended. The profile belongs to this save.</source>
        <translation>Una banda agrupa atributos que progresan de forma parecida. Hasta “totalmente entrenable hasta” el entrenamiento funciona por completo; después su efecto baja de forma lineal hasta “bloqueado desde”; “siempre” significa que nunca se bloquea. El peso refuerza o debilita una banda en la recomendación. Las bandas marcadas como “Solo aprendizaje” aparecen únicamente como nota de aprendizaje. Los atributos sin banda no se recomiendan. El perfil pertenece a esta partida.</translation>
    </message>
    <message>
        <source>Colors and club header of this save.</source>
        <translation>Colores y cabecera del club de esta partida.</translation>
    </message>
    <message>
        <source>Colour Scheme</source>
        <translation>Esquema de colores</translation>
    </message>
    <message>
        <source>Night (dark)</source>
        <translation>Noche (oscuro)</translation>
    </message>
    <message>
        <source>Day (light)</source>
        <translation>Día (claro)</translation>
    </message>
    <message>
        <source>Mode</source>
        <translation>Modo</translation>
    </message>
    <message>
        <source>Template</source>
        <translation>Plantilla de colores</translation>
    </message>
    <message>
        <source>Save as own template …</source>
        <translation>Guardar como plantilla propia …</translation>
    </message>
    <message>
        <source>Saves the colors below (day and night) as your own template. Own templates are available in every save and are kept across updates.</source>
        <translation>Guarda los colores de abajo (día y noche) como plantilla propia. Las plantillas propias están disponibles en todas las partidas y se conservan con las actualizaciones.</translation>
    </message>
    <message>
        <source>Delete template</source>
        <translation>Eliminar plantilla</translation>
    </message>
    <message>
        <source>A preset sets a calm anthracite base and uses only the club colours as accents (header, buttons, interaction). Colours below can then be freely adjusted — that switches to &apos;Custom&apos;.</source>
        <translation>Un preajuste pone una base antracita tranquila y usa los colores del club solo como acentos (cabecera, botones, interacción). Después puedes ajustar libremente los colores de abajo; eso cambia a &apos;Personalizado&apos;.</translation>
    </message>
    <message>
        <source>Club header</source>
        <translation>Cabecera del club</translation>
    </message>
    <message>
        <source>Club colors with crest</source>
        <translation>Colores del club con escudo</translation>
    </message>
    <message>
        <source>Single color (&quot;Header&quot; color)</source>
        <translation>Un solo color (color &quot;Cabecera&quot;)</translation>
    </message>
    <message>
        <source>Style</source>
        <translation>Estilo</translation>
    </message>
    <message>
        <source>Also show the crest as a subtle silhouette</source>
        <translation>Mostrar también el escudo como silueta discreta</translation>
    </message>
    <message>
        <source>The club header uses the &quot;Primary&quot; color as its surface and &quot;Interaction&quot; as a narrow stripe. If the colors are too light or too bright, the Analyzer darkens the surface just enough to keep name and stadium readable.</source>
        <translation>La cabecera del club usa el color &quot;Principal&quot; como superficie e &quot;Interacción&quot; como franja estrecha. Si los colores son demasiado claros o brillantes, el analizador oscurece la superficie lo justo para que el nombre y el estadio se puedan leer.</translation>
    </message>
    <message>
        <source>Colors</source>
        <translation>Colores</translation>
    </message>
    <message>
        <source>Click a color to open the color picker.</source>
        <translation>Haz clic en un color para abrir el selector de colores.</translation>
    </message>
    <message>
        <source>Background</source>
        <translation>Fondo</translation>
    </message>
    <message>
        <source>Panel / Cards</source>
        <translation>Panel / tarjetas</translation>
    </message>
    <message>
        <source>Sidebar</source>
        <translation>Barra lateral</translation>
    </message>
    <message>
        <source>Header</source>
        <translation>Cabecera</translation>
    </message>
    <message>
        <source>Primary / Buttons</source>
        <translation>Principal / botones</translation>
    </message>
    <message>
        <source>Interaction (tabs, sliders)</source>
        <translation>Interacción (pestañas, controles deslizantes)</translation>
    </message>
    <message>
        <source>Text</source>
        <translation>Texto</translation>
    </message>
    <message>
        <source>Night</source>
        <translation>Noche</translation>
    </message>
    <message>
        <source>Day</source>
        <translation>Día</translation>
    </message>
    <message>
        <source>Choose colour</source>
        <translation>Elegir color</translation>
    </message>
    <message>
        <source>How ratings are coloured in tables, on the pitch and on the dashboard.</source>
        <translation>Cómo se colorean las valoraciones en las tablas, en el campo y en el panel.</translation>
    </message>
    <message>
        <source>Colour scheme</source>
        <translation>Esquema de colores</translation>
    </message>
    <message>
        <source>Scheme</source>
        <translation>Esquema</translation>
    </message>
    <message>
        <source>Save as own scheme …</source>
        <translation>Guardar como esquema propio …</translation>
    </message>
    <message>
        <source>Own colour schemes are available in every save and survive updates.</source>
        <translation>Los esquemas de colores propios están disponibles en todas las partidas y sobreviven a las actualizaciones.</translation>
    </message>
    <message>
        <source>Delete scheme</source>
        <translation>Eliminar esquema</translation>
    </message>
    <message>
        <source>&quot;Original&quot; is the rainbow of earlier versions. &quot;Rarity&quot; colours in tiers like items in role-playing games (Poor, Common, Uncommon, Rare, Epic, Legendary). &quot;Colour-blind friendly&quot; stays distinguishable with red-green colour blindness. Changing a colour or border below turns it into &quot;Custom&quot;; &quot;Save as own scheme&quot; keeps it. The Analyzer picks light or dark text automatically so it stays readable on every colour.</source>
        <translation>&quot;Original&quot; es el arcoíris de versiones anteriores. &quot;Rareza&quot; colorea por niveles como los objetos de los juegos de rol (Pobre, Común, Poco común, Raro, Épico, Legendario). &quot;Apto para daltónicos&quot; sigue siendo distinguible con daltonismo rojo-verde. Cambiar un color o un límite de abajo lo convierte en &quot;Personalizado&quot;; &quot;Guardar como esquema propio&quot; lo conserva. El analizador elige automáticamente texto claro u oscuro para que siga siendo legible en cada color.</translation>
    </message>
    <message>
        <source>Bands and colours</source>
        <translation>Bandas y colores</translation>
    </message>
    <message>
        <source>From which value a colour applies, separately for outfield players and goalkeepers.</source>
        <translation>A partir de qué valor se aplica un color, por separado para jugadores de campo y porteros.</translation>
    </message>
    <message>
        <source>A soft transition mixes the colours of neighbouring bands within this distance of the border, so that 71.5 and 72.5 no longer look completely different. Bands without fill are never mixed. Goalkeepers have their own borders because their rating uses a different basis.</source>
        <translation>Una transición suave mezcla los colores de las bandas vecinas dentro de esta distancia al límite, para que 71,5 y 72,5 ya no se vean completamente distintos. Las bandas sin relleno nunca se mezclan. Los porteros tienen sus propios límites porque su valoración usa otra base.</translation>
    </message>
    <message>
        <source>%1 (own)</source>
        <translation>%1 (propio)</translation>
    </message>
    <message>
        <source>Own colour scheme</source>
        <translation>Esquema de colores propio</translation>
    </message>
    <message>
        <source>Name:</source>
        <translation>Nombre:</translation>
    </message>
    <message>
        <source>The colour scheme could not be saved: %1</source>
        <translation>No se pudo guardar el esquema de colores: %1</translation>
    </message>
    <message>
        <source>Delete the colour scheme &quot;%1&quot;?</source>
        <translation>¿Eliminar el esquema de colores &quot;%1&quot;?</translation>
    </message>
    <message>
        <source>Custom</source>
        <translation>Personalizado</translation>
    </message>
    <message>
        <source>Will be read when you save.</source>
        <translation>Se leerá al guardar.</translation>
    </message>
    <message>
        <source>Folder not found or without graphics packs (config.xml): %1</source>
        <translation>Carpeta no encontrada o sin packs gráficos (config.xml): %1</translation>
    </message>
    <message>
        <source>Reading graphics packs…</source>
        <translation>Leyendo packs gráficos…</translation>
    </message>
    <message>
        <source>%1 portraits and %2 club crests found.</source>
        <translation>Se encontraron %1 retratos y %2 escudos de clubes.</translation>
    </message>
    <message>
        <source>No portraits or crests found. Are the packs with their config.xml in this folder?</source>
        <translation>No se encontraron retratos ni escudos. ¿Están los packs con su config.xml en esta carpeta?</translation>
    </message>
    <message>
        <source>There is no crest for this club ID in the folder.</source>
        <translation>No hay ningún escudo para esta ID de club en la carpeta.</translation>
    </message>
    <message>
        <source>Choose club logo</source>
        <translation>Elegir escudo del club</translation>
    </message>
    <message>
        <source>Images (*.png *.jpg *.jpeg *.bmp);;All files (*)</source>
        <translation>Imágenes (*.png *.jpg *.jpeg *.bmp);;Todos los archivos (*)</translation>
    </message>
    <message>
        <source>The file could not be loaded as an image.</source>
        <translation>No se pudo cargar el archivo como imagen.</translation>
    </message>
    <message>
        <source>The logo could not be saved.
%1</source>
        <translation>No se pudo guardar el escudo.
%1</translation>
    </message>
    <message>
        <source>The logo could not be removed.
%1</source>
        <translation>No se pudo quitar el escudo.
%1</translation>
    </message>
    <message>
        <source>(no logo)</source>
        <translation>(sin escudo)</translation>
    </message>
    <message>
        <source>Choose national flag</source>
        <translation>Elegir bandera nacional</translation>
    </message>
    <message>
        <source>National flag</source>
        <translation>Bandera nacional</translation>
    </message>
    <message>
        <source>The flag could not be saved.
%1</source>
        <translation>No se pudo guardar la bandera.
%1</translation>
    </message>
    <message>
        <source>The flag could not be removed.
%1</source>
        <translation>No se pudo quitar la bandera.
%1</translation>
    </message>
    <message>
        <source>(no flag)</source>
        <translation>(sin bandera)</translation>
    </message>
    <message>
        <source>Custom</source>
        <comment>league</comment>
        <translation>Personalizado</translation>
    </message>
    <message>
        <source>%1 (own)</source>
        <comment>league</comment>
        <translation>%1 (propia)</translation>
    </message>
    <message>
        <source>Custom (not saved)</source>
        <translation>Personalizado (sin guardar)</translation>
    </message>
    <message>
        <source>Save own color template</source>
        <translation>Guardar plantilla de colores propia</translation>
    </message>
    <message>
        <source>League:</source>
        <translation>Liga:</translation>
    </message>
    <message>
        <source>A league files the template with the clubs of that league. &quot;Custom&quot; collects templates without a league. The same name in the same league replaces the template.</source>
        <translation>Una liga archiva la plantilla junto a los clubes de esa liga. &quot;Personalizado&quot; reúne las plantillas sin liga. El mismo nombre en la misma liga reemplaza la plantilla.</translation>
    </message>
    <message>
        <source>Color template</source>
        <translation>Plantilla de colores</translation>
    </message>
    <message>
        <source>The template could not be saved.

%1</source>
        <translation>No se pudo guardar la plantilla.

%1</translation>
    </message>
    <message>
        <source>Delete color template</source>
        <translation>Eliminar plantilla de colores</translation>
    </message>
    <message>
        <source>Delete your template &quot;%1&quot;? Saves that use it keep their colors.</source>
        <translation>¿Eliminar tu plantilla &quot;%1&quot;? Las partidas que la usan conservan sus colores.</translation>
    </message>
    <message>
        <source>The template could not be deleted.

%1</source>
        <translation>No se pudo eliminar la plantilla.

%1</translation>
    </message>
    <message>
        <source>Switch, create or take over saves. These actions apply immediately.</source>
        <translation>Cambia, crea o adopta partidas. Estas acciones se aplican al instante.</translation>
    </message>
    <message>
        <source>Active save</source>
        <translation>Partida activa</translation>
    </message>
    <message>
        <source>Switch</source>
        <translation>Cambiar</translation>
    </message>
    <message>
        <source>Database</source>
        <translation>Base de datos</translation>
    </message>
    <message>
        <source>New save …</source>
        <translation>Nueva partida …</translation>
    </message>
    <message>
        <source>Import legacy database …</source>
        <translation>Importar base de datos antigua …</translation>
    </message>
    <message>
        <source>Activate imported database &apos;%1&apos; now?</source>
        <translation>¿Activar ahora la base de datos importada &apos;%1&apos;?</translation>
    </message>
    <message>
        <source>Startup</source>
        <translation>Inicio</translation>
    </message>
    <message>
        <source>Always open the last used save at startup</source>
        <translation>Abrir siempre la última partida usada al iniciar</translation>
    </message>
    <message>
        <source>Unticked, the start screen with your saves appears at startup. Ticked, you can still bring it up by holding Shift while the app starts.</source>
        <translation>Sin marcar, al iniciar aparece la pantalla de inicio con tus partidas. Marcado, aún puedes mostrarla manteniendo pulsada Mayús mientras se inicia la app.</translation>
    </message>
    <message>
        <source>Updates</source>
        <translation>Actualizaciones</translation>
    </message>
    <message>
        <source>Check for new versions at startup</source>
        <translation>Buscar nuevas versiones al iniciar</translation>
    </message>
    <message>
        <source>Include test versions</source>
        <translation>Incluir versiones de prueba</translation>
    </message>
    <message>
        <source>Test versions come before a release, for trying out new features. They can still contain errors.</source>
        <translation>Las versiones de prueba salen antes de una publicación, para probar novedades. Todavía pueden contener errores.</translation>
    </message>
    <message>
        <source>Show what&apos;s new after an update</source>
        <translation>Mostrar las novedades tras una actualización</translation>
    </message>
    <message>
        <source>Once, at the first start of a new version, in the language of the app. Works without the update check.</source>
        <translation>Una vez, en el primer inicio de una nueva versión, en el idioma de la aplicación. Funciona sin la comprobación de actualizaciones.</translation>
    </message>
    <message>
        <source>Check now</source>
        <translation>Comprobar ahora</translation>
    </message>
    <message>
        <source>The check only asks GitHub for the latest version number and its release notes. No data about you, your saves or your players is sent. A new version is shown as a hint with its changes and a download button that opens the release page; nothing is installed automatically. Without the check the app makes no connection to the internet.</source>
        <translation>La comprobación solo pide a GitHub el número de la última versión y sus notas. No se envía ningún dato sobre ti, tus partidas ni tus jugadores. Una nueva versión aparece como aviso con sus cambios y un botón de descarga que abre la página de la publicación; no se instala nada automáticamente. Sin la comprobación, la aplicación nunca se conecta a internet.</translation>
    </message>
    <message>
        <source>Data folder</source>
        <translation>Carpeta de datos</translation>
    </message>
    <message>
        <source>Can be changed in bootstrap.ini.</source>
        <translation>Se puede cambiar en bootstrap.ini.</translation>
    </message>
    <message>
        <source>Version %1 · last checked %2</source>
        <translation>Versión %1 · última comprobación %2</translation>
    </message>
    <message>
        <source>Version %1</source>
        <translation>Versión %1</translation>
    </message>
    <message>
        <source>Version %1 is available.</source>
        <translation>La versión %1 está disponible.</translation>
    </message>
    <message>
        <source>You are using the latest version (%1).</source>
        <translation>Estás usando la última versión (%1).</translation>
    </message>
    <message>
        <source>GitHub could not be reached. Please try again later.</source>
        <translation>No se pudo conectar con GitHub. Inténtalo más tarde.</translation>
    </message>
    <message>
        <source>Checking …</source>
        <translation>Comprobando …</translation>
    </message>
    <message>
        <source>No profile active.</source>
        <translation>Ningún perfil activo.</translation>
    </message>
    <message>
        <source>Active: %1</source>
        <translation>Activo: %1</translation>
    </message>
    <message>
        <source>The save contains players. Please create a new save for a different version.</source>
        <translation>La partida contiene jugadores. Crea una partida nueva para otra versión.</translation>
    </message>
    <message>
        <source>Default (no restriction)</source>
        <translation>Predeterminado (sin restricción)</translation>
    </message>
    <message>
        <source>Weights for %1 saves.</source>
        <translation>Pesos para partidas de %1.</translation>
    </message>
    <message>
        <source>Applies to the save “%1”</source>
        <translation>Se aplica a la partida “%1”</translation>
    </message>
    <message>
        <source>%1: text/background contrast only %2:1 (WCAG recommends at least 4.5:1)</source>
        <translation>%1: contraste texto/fondo de solo %2:1 (WCAG recomienda al menos 4,5:1)</translation>
    </message>
    <message>
        <source>Text/background contrast OK</source>
        <translation>Contraste texto/fondo correcto</translation>
    </message>
    <message>
        <source>The settings could not be saved. The save keeps its previous state.

%1</source>
        <translation>No se pudieron guardar los ajustes. La partida conserva su estado anterior.

%1</translation>
    </message>
    <message>
        <source>Settings saved.</source>
        <translation>Ajustes guardados.</translation>
    </message>
    <message>
        <source>below %1: does not play there</source>
        <translation>por debajo de %1: no juega ahí</translation>
    </message>
    <message>
        <source>from %1: %2</source>
        <translation>desde %1: %2</translation>
    </message>
    <message>
        <source>Position familiarity: cut-off</source>
        <translation>Familiaridad con la demarcación: umbral</translation>
    </message>
    <message>
        <source>Factor at the cut-off</source>
        <translation>Factor en el umbral</translation>
    </message>
    <message>
        <source>Position familiarity runs from 1 to 20 (the coloured dots in the game). From 8 upwards a player plays a position without a measurable penalty, so 8 is the default for the full value. Below the cut-off (default 5) he is not picked for that position. In between, his value there drops slightly along the curve. You can change both values here; the factor at the cut-off and the curve shape fine-tune the drop. Goalkeepers stay in goal.</source>
        <translation>La familiaridad con la demarcación va de 1 a 20 (los puntos de colores del juego). Desde 8, un jugador juega una demarcación sin penalización medible, por eso 8 es el valor por defecto para el valor completo. Por debajo del umbral (5 por defecto) no se le alinea en esa demarcación. Entre ambos, su valor ahí baja ligeramente según la curva. Puedes cambiar ambos valores aquí; el factor en el umbral y la forma de la curva ajustan la bajada. Los porteros se quedan en la portería.</translation>
    </message>
    <message>
        <source>Automatic line-up (FM27 and later)</source>
        <translation>Alineación automática (FM27 y posteriores)</translation>
    </message>
    <message>
        <source>Strict</source>
        <translation>Estricto</translation>
    </message>
    <message>
        <source>Balanced</source>
        <translation>Equilibrado</translation>
    </message>
    <message>
        <source>Free</source>
        <translation>Libre</translation>
    </message>
    <message>
        <source>Side switches between the line-ups</source>
        <translation>Cambios de banda entre las alineaciones</translation>
    </message>
    <message>
        <source>Line without the ball</source>
        <translation>Línea sin posesión</translation>
    </message>
    <message>
        <source>Left ↔ right</source>
        <translation>Izquierda ↔ derecha</translation>
    </message>
    <message>
        <source>Centre ↔ flank</source>
        <translation>Centro ↔ banda</translation>
    </message>
    <message>
        <source>Defence</source>
        <translation>Defensa</translation>
    </message>
    <message>
        <source>Wing-backs and defensive midfield</source>
        <translation>Carrileros y mediocentro defensivo</translation>
    </message>
    <message>
        <source>Midfield</source>
        <translation>Mediocampo</translation>
    </message>
    <message>
        <source>Attacking midfield</source>
        <translation>Mediapunta</translation>
    </message>
    <message>
        <source>Strikers</source>
        <translation>Delanteros</translation>
    </message>
    <message>
        <source>Back to default (Balanced)</source>
        <translation>Volver al valor por defecto (Equilibrado)</translation>
    </message>
    <message>
        <source>Customize</source>
        <translation>Personalizar</translation>
    </message>
    <message>
        <source>DWRS allowance for specialists</source>
        <translation>Margen DWRS para especialistas</translation>
    </message>
    <message>
        <source>When two line-ups are almost equal, the one whose players know their positions better wins: up to this many DWRS for the whole team. A clearly better player still plays. 0 turns this off. Default 2.</source>
        <translation>Cuando dos alineaciones son casi iguales, gana aquella cuyos jugadores conocen mejor sus demarcaciones: hasta estos DWRS para todo el equipo. Un jugador claramente mejor juega igualmente. 0 lo desactiva. Por defecto 2.</translation>
    </message>
    <message>
        <source>Applies when the app picks the Best XI and B-team itself. Without the ball a player has his base position; with the ball he may move elsewhere. Changes of height are always allowed. Balanced keeps every player on his flank (left stays left, right stays right), except on the attacking-midfield line, where wingers may swap. Strict keeps wingers on their flank too, and keeps defenders and defensive midfielders in the centre or on the flank. Free allows every switch. Places you set by right-click are never restricted, and a place only stays empty if it would without the rules too.</source>
        <translation>Se aplica cuando la app elige sola el Mejor XI y el Equipo B. Sin posesión, un jugador ocupa su demarcación base; con posesión puede moverse a otro sitio. Los cambios de altura siempre están permitidos. Equilibrado mantiene a cada jugador en su banda (la izquierda sigue a la izquierda, la derecha a la derecha), salvo en la línea de mediapuntas, donde los extremos pueden intercambiarse. Estricto mantiene también a los extremos en su banda y deja a defensas y mediocentros defensivos o en el centro o en la banda. Libre permite cualquier cambio. Los puestos que fijas con clic derecho nunca se limitan, y un puesto solo queda vacío si también quedaría vacío sin las reglas.</translation>
    </message>
</context>
<context>
    <name>fm::SigningAdvisorTab</name>
    <message>
        <source>⛔ Unfilled</source>
        <translation>⛔ Sin ocupar</translation>
    </message>
    <message>
        <source>🕳️⚠️ Hidden + Obvious</source>
        <translation>🕳️⚠️ Oculto + evidente</translation>
    </message>
    <message>
        <source>🕳️ Hidden</source>
        <translation>🕳️ Oculto</translation>
    </message>
    <message>
        <source>⚠️ Obvious</source>
        <translation>⚠️ Evidente</translation>
    </message>
    <message>
        <source>Budget (market value up to):</source>
        <translation>Presupuesto (valor de mercado hasta):</translation>
    </message>
    <message>
        <source> M</source>
        <translation> M</translation>
    </message>
    <message>
        <source>Highest market value of a candidate (lower end of the range as FM exports it). 0 = free transfers only.</source>
        <translation>Valor de mercado más alto de un candidato (extremo inferior del rango tal como lo exporta FM). 0 = solo traspasos libres.</translation>
    </message>
    <message>
        <source>No limit</source>
        <translation>Sin límite</translation>
    </message>
    <message>
        <source>Max age:</source>
        <translation>Edad máx.:</translation>
    </message>
    <message>
        <source>Shortlist only</source>
        <translation>Solo preselección</translation>
    </message>
    <message>
        <source>How is this calculated?</source>
        <translation>¿Cómo se calcula?</translation>
    </message>
    <message>
        <source>Show or hide the explanation</source>
        <translation>Mostrar u ocultar la explicación</translation>
    </message>
    <message>
        <source>For every position the best players of the filtered market are added to the squad on trial, and the starting XI and B-team are lined up again, provably optimally, each time (as on &apos;First team&apos;). &apos;XI +&apos; is how much the starting XI&apos;s total DWRS rises — with every knock-on effect: if a versatile player moves to a better position thanks to the newcomer, that counts too (column &apos;Knock-on&apos;). A position that merely looks weak, but for which the market offers nobody better, therefore does not end up on top. &apos;Better on market&apos; counts how many players of the filtered market are better in the role than your current one. Signings are calculated without an agreed playing time; &apos;Not for Sale&apos; players are left out.</source>
        <translation>Para cada posición, los mejores jugadores del mercado filtrado se añaden a prueba a la plantilla y se vuelven a alinear el once inicial y el equipo B, cada vez de forma demostrablemente óptima (como en &apos;Primer equipo&apos;). &apos;XI +&apos; es cuánto sube el DWRS total del once inicial, con todos los efectos en cadena: si un jugador polivalente pasa a una posición mejor gracias al recién llegado, eso también cuenta (columna &apos;En cadena&apos;). Una posición que solo parece débil, pero para la que el mercado no ofrece a nadie mejor, no acaba arriba. &apos;Mejores en el mercado&apos; cuenta cuántos jugadores del mercado filtrado son mejores en el rol que el tuyo actual. Los fichajes se calculan sin minutos acordados; los jugadores &apos;No a la venta&apos; se dejan fuera.</translation>
    </message>
    <message>
        <source>Slot</source>
        <translation>Puesto</translation>
    </message>
    <message>
        <source>Role</source>
        <translation>Rol</translation>
    </message>
    <message>
        <source>Current</source>
        <translation>Actual</translation>
    </message>
    <message>
        <source>DWRS</source>
        <translation>DWRS</translation>
    </message>
    <message>
        <source>XI +</source>
        <translation>XI +</translation>
    </message>
    <message>
        <source>Best signing</source>
        <translation>Mejor fichaje</translation>
    </message>
    <message>
        <source>Market Value</source>
        <translation>Valor de mercado</translation>
    </message>
    <message>
        <source>B-team +</source>
        <translation>Equipo B +</translation>
    </message>
    <message>
        <source>Better on market</source>
        <translation>Mejores en el mercado</translation>
    </message>
    <message>
        <source>Players of the filtered market who are better in the role than your current one — out of all who can play the position.</source>
        <translation>Jugadores del mercado filtrado que son mejores en el rol que el tuyo actual, de entre todos los que pueden jugar en la posición.</translation>
    </message>
    <message>
        <source>Name</source>
        <translation>Nombre</translation>
    </message>
    <message>
        <source>Age</source>
        <translation>Edad</translation>
    </message>
    <message>
        <source>Club</source>
        <translation>Club</translation>
    </message>
    <message>
        <source>Position</source>
        <translation>Posición</translation>
    </message>
    <message>
        <source>Wage</source>
        <translation>Salario</translation>
    </message>
    <message>
        <source>Personality</source>
        <translation>Personalidad</translation>
    </message>
    <message>
        <source>Knock-on</source>
        <translation>En cadena</translation>
    </message>
    <message>
        <source>Gap analysis: line-up anomalies</source>
        <translation>Análisis de huecos: anomalías de la alineación</translation>
    </message>
    <message>
        <source>Starters clearly below the team median (obvious) or not in their best position or on their side (hidden) — without looking at the market.</source>
        <translation>Titulares claramente por debajo de la mediana del equipo (evidente) o fuera de su mejor posición o de su banda (oculto), sin mirar el mercado.</translation>
    </message>
    <message>
        <source>Player</source>
        <translation>Jugador</translation>
    </message>
    <message>
        <source>Type</source>
        <translation>Tipo</translation>
    </message>
    <message>
        <source>Gap Score</source>
        <translation>Puntuación de hueco</translation>
    </message>
    <message>
        <source>Why</source>
        <translation>Por qué</translation>
    </message>
    <message>
        <source>Starting XI</source>
        <translation>Once inicial</translation>
    </message>
    <message>
        <source>B-Team</source>
        <translation>Equipo B</translation>
    </message>
    <message>
        <source>Please choose your club first (Overview or Settings).</source>
        <translation>Elige primero tu club (Resumen o Ajustes).</translation>
    </message>
    <message>
        <source>Filtered market: %1 players, %2 of them simulated as a signing.</source>
        <translation>Mercado filtrado: %1 jugadores, %2 de ellos simulados como fichaje.</translation>
    </message>
    <message>
        <source>With these filters the market offers nobody who improves the starting XI.</source>
        <translation>Con estos filtros, el mercado no ofrece a nadie que mejore el once inicial.</translation>
    </message>
    <message>
        <source>Biggest lever: &lt;b&gt;%1 · %2&lt;/b&gt; — %3 (%4, %5) adds %6 DWRS to the starting XI.</source>
        <translation>Mayor palanca: &lt;b&gt;%1 · %2&lt;/b&gt;: %3 (%4, %5) añade %6 de DWRS al once inicial.</translation>
    </message>
    <message>
        <source>Then: %1.</source>
        <translation>Después: %1.</translation>
    </message>
    <message>
        <source>— unfilled —</source>
        <translation>— sin ocupar —</translation>
    </message>
    <message>
        <source>nobody better</source>
        <translation>nadie mejor</translation>
    </message>
    <message>
        <source>%1 of %2</source>
        <translation>%1 de %2</translation>
    </message>
    <message>
        <source>Squad</source>
        <translation>Plantilla</translation>
    </message>
    <message>
        <source>For %1 (%2) the filtered market has nobody who improves the starting XI.</source>
        <translation>Para %1 (%2), el mercado filtrado no tiene a nadie que mejore el once inicial.</translation>
    </message>
    <message>
        <source>Signing options for %1 (%2)</source>
        <translation>Opciones de fichaje para %1 (%2)</translation>
    </message>
    <message>
        <source>Thresholds — Hidden: %1 · Obvious: %2 · Wrong-side penalty: %3 (adjustable under Settings → Squad and analysis)</source>
        <translation>Umbrales: oculto %1 · evidente %2 · penalización por banda equivocada %3 (ajustable en Ajustes → Plantilla y análisis)</translation>
    </message>
    <message>
        <source>✅ No significant gaps found with the current thresholds.</source>
        <translation>✅ No se encontraron huecos importantes con los umbrales actuales.</translation>
    </message>
    <message>
        <source>%1 notable position(s) found — worst first.</source>
        <translation>%1 posición(es) destacada(s) encontrada(s); la peor primero.</translation>
    </message>
</context>
<context>
    <name>fm::SquadMatrixPage</name>
    <message>
        <source>Squad Matrix</source>
        <translation>Matriz de la plantilla</translation>
    </message>
    <message>
        <source>Tactic:</source>
        <translation>Táctica:</translation>
    </message>
    <message>
        <source>Extra details</source>
        <translation>Detalles adicionales</translation>
    </message>
    <message>
        <source>Scouting</source>
        <translation>Ojeo</translation>
    </message>
    <message>
        <source>My Squad</source>
        <translation>Mi plantilla</translation>
    </message>
    <message>
        <source>%1 years</source>
        <translation>%1 años</translation>
    </message>
    <message>
        <source>No limit</source>
        <translation>Sin límite</translation>
    </message>
    <message>
        <source>Squad Matrix – Scouting</source>
        <translation>Matriz de la plantilla – Ojeo</translation>
    </message>
    <message>
        <source>Squad Matrix – My Squad</source>
        <translation>Matriz de la plantilla – Mi plantilla</translation>
    </message>
    <message>
        <source>Filter/Sorting:</source>
        <translation>Filtro/orden:</translation>
    </message>
    <message>
        <source>Sort and filter by a role. A “Δ” column then shows how far the player is above or below the best player of your first team.</source>
        <translation>Ordena y filtra por un rol. Una columna “Δ” muestra entonces cuánto está el jugador por encima o por debajo del mejor jugador de tu primer equipo.</translation>
    </message>
    <message>
        <source>Nation:</source>
        <translation>Nación:</translation>
    </message>
    <message>
        <source>Restrict by nationality (independent of the talent filter): your own country, foreigners or a specific nation — useful for registration rules.</source>
        <translation>Limita por nacionalidad (independientemente del filtro de talento): tu propio país, extranjeros o una nación concreta; útil para las reglas de inscripción.</translation>
    </message>
    <message>
        <source>Free agents only</source>
        <translation>Solo agentes libres</translation>
    </message>
    <message>
        <source>Free agents only: transfer value explicitly 0 or no club set (regardless of how the club is labelled). The value cap is ignored; sortable by role/talent.</source>
        <translation>Solo agentes libres: valor de traspaso explícitamente 0 o sin club (sin importar cómo se llame el club). Se ignora el tope de valor; se puede ordenar por rol/talento.</translation>
    </message>
    <message>
        <source>Hide retired/stale</source>
        <translation>Ocultar retirados/desactualizados</translation>
    </message>
    <message>
        <source>Hides players whose club is set to &apos;Retired&apos; or who were missing from the latest full exports (except your own club and the shortlist).</source>
        <translation>Oculta a los jugadores cuyo club es &apos;Retired&apos; o que faltaban en las últimas exportaciones completas (excepto tu propio club y la preselección).</translation>
    </message>
    <message>
        <source>DWRS:</source>
        <translation>DWRS:</translation>
    </message>
    <message>
        <source>Age:</source>
        <translation>Edad:</translation>
    </message>
    <message>
        <source>Max. Value:</source>
        <translation>Valor máx.:</translation>
    </message>
    <message>
        <source>Talent Filter</source>
        <translation>Filtro de talento</translation>
    </message>
    <message>
        <source>Nationality:</source>
        <translation>Nacionalidad:</translation>
    </message>
    <message>
        <source>Domestic</source>
        <translation>Nacionales</translation>
    </message>
    <message>
        <source>Foreign</source>
        <translation>Extranjeros</translation>
    </message>
    <message>
        <source>Any</source>
        <translation>Cualquiera</translation>
    </message>
    <message>
        <source>Max. Age:</source>
        <translation>Edad máx.:</translation>
    </message>
    <message>
        <source>Min. Det + Wor:</source>
        <translation>Det + Sac mín.:</translation>
    </message>
    <message>
        <source>Only good personalities</source>
        <translation>Solo personalidades buenas</translation>
    </message>
    <message>
        <source>Talent Score = best DWRS of the displayed roles + 2 per year below the age cap + (Det + WR − 20) / 4 + 3 (good) / − 5 (bad personality). A rough development estimate, not hidden potential ability. Attribute ranges use their midpoint; unknown attributes are neutral at 10. Compare players with the same roles and age caps.</source>
        <translation>Puntuación de talento = mejor DWRS de los roles mostrados + 2 por cada año por debajo del tope de edad + (Det + Sac − 20) / 4 + 3 (personalidad buena) / − 5 (mala). Una estimación aproximada de la progresión, no la habilidad potencial oculta. Los rangos de atributos usan su punto medio; los atributos desconocidos cuentan como neutros con 10. Compara jugadores con los mismos roles y topes de edad.</translation>
    </message>
    <message>
        <source>Attribute thresholds</source>
        <translation>Umbrales de atributos</translation>
    </message>
    <message>
        <source>Highlights players whose attribute reaches the threshold, e.g. Decisions for an AM(C) or Crossing for full-backs. Each threshold gets its own column, “Thresholds” counts the ones met. Uses the middle of the scouted range.</source>
        <translation>Resalta a los jugadores cuyo atributo alcanza el umbral, p. ej., Decisiones para un MP(C) o Centros para los laterales. Cada umbral tiene su propia columna; “Umbrales” cuenta los cumplidos. Usa el centro del rango ojeado.</translation>
    </message>
    <message>
        <source>+ Attribute</source>
        <translation>+ Atributo</translation>
    </message>
    <message>
        <source>Only show players who meet all thresholds</source>
        <translation>Mostrar solo jugadores que cumplen todos los umbrales</translation>
    </message>
    <message>
        <source>Scouted Players</source>
        <translation>Jugadores ojeados</translation>
    </message>
    <message>
        <source>Show:</source>
        <translation>Mostrar:</translation>
    </message>
    <message>
        <source>First team</source>
        <translation>Primer equipo</translation>
    </message>
    <message>
        <source>Second Team</source>
        <translation>Filial</translation>
    </message>
    <message>
        <source>Both</source>
        <translation>Ambos</translation>
    </message>
    <message>
        <source>Only players up to the youth age limits from the settings (outfield players and goalkeepers separately).</source>
        <translation>Solo jugadores hasta los límites de edad juvenil de los ajustes (jugadores de campo y porteros por separado).</translation>
    </message>
    <message>
        <source>My Club</source>
        <translation>Mi club</translation>
    </message>
    <message>
        <source>Search by name…</source>
        <translation>Buscar por nombre…</translation>
    </message>
    <message>
        <source>Export CSV</source>
        <translation>Exportar CSV</translation>
    </message>
    <message>
        <source>Freshness</source>
        <translation>Actualidad</translation>
    </message>
    <message>
        <source>★</source>
        <translation>★</translation>
    </message>
    <message>
        <source>Name</source>
        <translation>Nombre</translation>
    </message>
    <message>
        <source>Data outdated: not seen in the last %1 full exports.</source>
        <translation>Datos desactualizados: no aparece en las últimas %1 exportaciones completas.</translation>
    </message>
    <message>
        <source>Age</source>
        <translation>Edad</translation>
    </message>
    <message>
        <source>Talent</source>
        <translation>Talento</translation>
    </message>
    <message>
        <source>Position</source>
        <translation>Posición</translation>
    </message>
    <message>
        <source>Personality</source>
        <translation>Personalidad</translation>
    </message>
    <message>
        <source>Club</source>
        <translation>Club</translation>
    </message>
    <message>
        <source>Market Value</source>
        <translation>Valor de mercado</translation>
    </message>
    <message>
        <source>Wage</source>
        <translation>Salario</translation>
    </message>
    <message>
        <source>Left Foot</source>
        <translation>Pierna izquierda</translation>
    </message>
    <message>
        <source>Right Foot</source>
        <translation>Pierna derecha</translation>
    </message>
    <message>
        <source>Height</source>
        <translation>Altura</translation>
    </message>
    <message>
        <source>Det</source>
        <translation>Det</translation>
    </message>
    <message>
        <source>Wor</source>
        <translation>Sac</translation>
    </message>
    <message>
        <source>Thresholds</source>
        <translation>Umbrales</translation>
    </message>
    <message>
        <source>⌀ Requirements</source>
        <translation>⌀ Requisitos</translation>
    </message>
    <message>
        <source>Mean DWRS in the required roles; for a bridge weighted with the in-possession share from the settings, as in Best XI.</source>
        <translation>DWRS medio en los roles exigidos; para un enlace, ponderado con la parte con posesión de los ajustes, como en el Mejor XI.</translation>
    </message>
    <message>
        <source>Δ %1 (%2)</source>
        <translation>Δ %1 (%2)</translation>
    </message>
    <message>
        <source>Difference to the value of the player the search was started for.</source>
        <translation>Diferencia respecto al valor del jugador para el que se inició la búsqueda.</translation>
    </message>
    <message>
        <source>All Roles</source>
        <translation>Todos los roles</translation>
    </message>
    <message>
        <source>All</source>
        <translation>Todos</translation>
    </message>
    <message>
        <source>Domestic (%1)</source>
        <translation>Nacionales (%1)</translation>
    </message>
    <message>
        <source>Foreigners</source>
        <translation>Extranjeros</translation>
    </message>
    <message>
        <source>Domestic (country missing in settings)</source>
        <translation>Nacionales (falta el país en los ajustes)</translation>
    </message>
    <message>
        <source>Youth only (up to %1, GK up to %2)</source>
        <translation>Solo juveniles (hasta %1, POR hasta %2)</translation>
    </message>
    <message>
        <source>Players from %1 (Second Team, %2)</source>
        <translation>Jugadores de %1 (filial, %2)</translation>
    </message>
    <message>
        <source>Players from %1 &amp; Second Team (%2)</source>
        <translation>Jugadores de %1 y filial (%2)</translation>
    </message>
    <message>
        <source>Players from %1 (%2)</source>
        <translation>Jugadores de %1 (%2)</translation>
    </message>
    <message>
        <source>Shortlist</source>
        <translation>Preselección</translation>
    </message>
    <message>
        <source>Requirements (value)</source>
        <translation>Requisitos (valor)</translation>
    </message>
    <message>
        <source>Free Agents (%1)</source>
        <translation>Agentes libres (%1)</translation>
    </message>
    <message>
        <source>Scouted Players (%1)</source>
        <translation>Jugadores ojeados (%1)</translation>
    </message>
    <message>
        <source>Remove threshold</source>
        <translation>Quitar umbral</translation>
    </message>
    <message>
        <source>CSV files (*.csv)</source>
        <translation>Archivos CSV (*.csv)</translation>
    </message>
</context>
<context>
    <name>fm::StartScreen</name>
    <message>
        <source>today, %1</source>
        <translation>hoy, %1</translation>
    </message>
    <message>
        <source>yesterday, %1</source>
        <translation>ayer, %1</translation>
    </message>
    <message>
        <source>%1 min ago</source>
        <translation>hace %1 min</translation>
    </message>
    <message>
        <source>%1 h ago</source>
        <translation>hace %1 h</translation>
    </message>
    <message>
        <source>1 day ago</source>
        <translation>hace 1 día</translation>
    </message>
    <message>
        <source>%1 days ago</source>
        <translation>hace %1 días</translation>
    </message>
    <message>
        <source>%1 weeks ago</source>
        <translation>hace %1 semanas</translation>
    </message>
    <message>
        <source>on %1</source>
        <translation>el %1</translation>
    </message>
    <message>
        <source>Switch save</source>
        <translation>Cambiar de partida</translation>
    </message>
    <message>
        <source>Version %1 · %2</source>
        <translation>Versión %1 · %2</translation>
    </message>
    <message>
        <source> and </source>
        <translation> y </translation>
    </message>
    <message>
        <source>New save</source>
        <translation>Nueva partida</translation>
    </message>
    <message>
        <source>FM version and first import</source>
        <translation>Versión de FM y primera importación</translation>
    </message>
    <message>
        <source>Open save file …</source>
        <translation>Abrir archivo de partida …</translation>
    </message>
    <message>
        <source>From another folder or a backup</source>
        <translation>Desde otra carpeta o una copia de seguridad</translation>
    </message>
    <message>
        <source>Take over FM24 data …</source>
        <translation>Adoptar datos de FM24 …</translation>
    </message>
    <message>
        <source>Old Streamlit version (migration)</source>
        <translation>Versión antigua de Streamlit (migración)</translation>
    </message>
    <message>
        <source>Language</source>
        <translation>Idioma</translation>
    </message>
    <message>
        <source>Toggle day/night</source>
        <translation>Alternar día/noche</translation>
    </message>
    <message>
        <source>Help</source>
        <translation>Ayuda</translation>
    </message>
    <message>
        <source>About %1, support and contact</source>
        <translation>Acerca de %1, soporte y contacto</translation>
    </message>
    <message>
        <source>Night</source>
        <translation>Noche</translation>
    </message>
    <message>
        <source>Day</source>
        <translation>Día</translation>
    </message>
    <message>
        <source>Recently used</source>
        <translation>Usadas recientemente</translation>
    </message>
    <message>
        <source>Search saves</source>
        <translation>Buscar partidas</translation>
    </message>
    <message>
        <source>Always open the last used save at startup</source>
        <translation>Abrir siempre la última partida usada al iniciar</translation>
    </message>
    <message>
        <source>The start screen is then skipped. Holding Shift at startup still shows it. Can be turned off in Settings → Saves.</source>
        <translation>Entonces se omite la pantalla de inicio. Si mantienes pulsada Mayús al iniciar, se sigue mostrando. Se puede desactivar en Ajustes → Partidas.</translation>
    </message>
    <message>
        <source>You can switch this off again in the settings at any time</source>
        <translation>Puedes volver a desactivarlo en los ajustes cuando quieras</translation>
    </message>
    <message>
        <source>Close</source>
        <translation>Cerrar</translation>
    </message>
    <message>
        <source>Open</source>
        <translation>Abrir</translation>
    </message>
    <message>
        <source>No saves yet</source>
        <translation>Todavía no hay partidas</translation>
    </message>
    <message>
        <source>A save belongs to one career in the game. It keeps your imports, roles, tactics and settings.</source>
        <translation>Una partida corresponde a una carrera en el juego. Guarda tus importaciones, roles, tácticas y ajustes.</translation>
    </message>
    <message>
        <source>Choose the FM version</source>
        <translation>Elige la versión de FM</translation>
    </message>
    <message>
        <source>Read in your save game (.fm)</source>
        <translation>Leer tu partida (.fm)</translation>
    </message>
    <message>
        <source>Set your club and key settings in the welcome assistant</source>
        <translation>Configura tu club y los ajustes principales en el asistente de bienvenida</translation>
    </message>
    <message>
        <source>open</source>
        <translation>abrir</translation>
    </message>
    <message>
        <source>No club yet</source>
        <translation>Todavía sin club</translation>
    </message>
    <message>
        <source>empty</source>
        <translation>vacía</translation>
    </message>
    <message>
        <source>%1 players</source>
        <translation>%1 jugadores</translation>
    </message>
    <message>
        <source>unreadable</source>
        <translation>ilegible</translation>
    </message>
    <message>
        <source>Tactic %1</source>
        <translation>Táctica %1</translation>
    </message>
    <message>
        <source>Import %1</source>
        <translation>Importación %1</translation>
    </message>
    <message>
        <source>no import yet</source>
        <translation>todavía sin importación</translation>
    </message>
    <message>
        <source>More actions</source>
        <translation>Más acciones</translation>
    </message>
    <message>
        <source>Open save</source>
        <translation>Abrir partida</translation>
    </message>
    <message>
        <source>“%1” could not be opened:

%2</source>
        <translation>No se pudo abrir “%1”:

%2</translation>
    </message>
    <message>
        <source>Rename …</source>
        <translation>Renombrar …</translation>
    </message>
    <message>
        <source>Duplicate …</source>
        <translation>Duplicar …</translation>
    </message>
    <message>
        <source>Show in folder</source>
        <translation>Mostrar en la carpeta</translation>
    </message>
    <message>
        <source>Delete …</source>
        <translation>Eliminar …</translation>
    </message>
    <message>
        <source>The open save cannot be renamed.</source>
        <translation>La partida abierta no se puede renombrar.</translation>
    </message>
    <message>
        <source>The open save cannot be deleted.</source>
        <translation>La partida abierta no se puede eliminar.</translation>
    </message>
    <message>
        <source>Open save file</source>
        <translation>Abrir archivo de partida</translation>
    </message>
    <message>
        <source>Saves (*.db);;All files (*)</source>
        <translation>Partidas (*.db);;Todos los archivos (*)</translation>
    </message>
    <message>
        <source>%1
Under which name should the save be added?</source>
        <translation>%1
¿Con qué nombre se debe añadir la partida?</translation>
    </message>
    <message>
        <source>Rename save</source>
        <translation>Renombrar partida</translation>
    </message>
    <message>
        <source>New name:</source>
        <translation>Nuevo nombre:</translation>
    </message>
    <message>
        <source>Duplicate save</source>
        <translation>Duplicar partida</translation>
    </message>
    <message>
        <source>Name of the copy:</source>
        <translation>Nombre de la copia:</translation>
    </message>
    <message>
        <source>%1 (copy)</source>
        <translation>%1 (copia)</translation>
    </message>
    <message>
        <source>Delete save</source>
        <translation>Eliminar partida</translation>
    </message>
    <message>
        <source>Really delete “%1”?

A backup is created automatically in the “backups” folder first. You can bring it back from there with “Open save file”.</source>
        <translation>¿Seguro que quieres eliminar “%1”?

Antes se crea automáticamente una copia de seguridad en la carpeta “backups”. Puedes recuperarla desde allí con “Abrir archivo de partida”.</translation>
    </message>
    <message>
        <source>The language will change after a restart. Restart now?</source>
        <translation>El idioma cambiará tras reiniciar. ¿Reiniciar ahora?</translation>
    </message>
</context>
<context>
    <name>fm::StrengthGridWidget</name>
    <message>
        <source>No data</source>
        <translation>Sin datos</translation>
    </message>
    <message>
        <source>%1 to the squad median (%2)</source>
        <translation>%1 respecto a la mediana de la plantilla (%2)</translation>
    </message>
</context>
<context>
    <name>fm::TacticExplorerPage</name>
    <message>
        <source>Tactic Comparison</source>
        <translation>Comparación de tácticas</translation>
    </message>
    <message>
        <source>Rates your squad against EVERY tactic to find the best fit — especially useful when taking over an unknown team. Sorted first by coverage (how many positions you can fill), then by strength (median DWRS of the best eleven, measured only over filled slots).</source>
        <translation>Valora tu plantilla frente a TODAS las tácticas para encontrar la que mejor encaja; especialmente útil al hacerte cargo de un equipo desconocido. Ordenado primero por cobertura (cuántas posiciones puedes cubrir) y después por fuerza (DWRS mediano del mejor once, medido solo sobre los puestos ocupados).</translation>
    </message>
    <message>
        <source>Tactic</source>
        <translation>Táctica</translation>
    </message>
    <message>
        <source>XI</source>
        <translation>XI</translation>
    </message>
    <message>
        <source>Empty</source>
        <translation>Vacíos</translation>
    </message>
    <message>
        <source>Thin</source>
        <translation>Escasos</translation>
    </message>
    <message>
        <source>Median</source>
        <translation>Mediana</translation>
    </message>
    <message>
        <source>Avg.</source>
        <translation>Media</translation>
    </message>
    <message>
        <source>GK/DEF/DM/MID/AM/ST = median DWRS per team part. Empty = slots the best eleven could not fill · Thin = only one suitable player (no backup).</source>
        <translation>POR/DEF/MC D/MED/MP/DL = DWRS mediano por parte del equipo. Vacíos = puestos que el mejor once no pudo cubrir · Escasos = solo un jugador adecuado (sin suplente).</translation>
    </message>
    <message>
        <source>Tactic in Detail</source>
        <translation>Táctica en detalle</translation>
    </message>
    <message>
        <source>Tactic:</source>
        <translation>Táctica:</translation>
    </message>
    <message>
        <source>Slot</source>
        <translation>Puesto</translation>
    </message>
    <message>
        <source>Role</source>
        <translation>Rol</translation>
    </message>
    <message>
        <source>Suitable Players</source>
        <translation>Jugadores adecuados</translation>
    </message>
    <message>
        <source>National Squad</source>
        <translation>Convocatoria de la selección</translation>
    </message>
    <message>
        <source>%1 squad</source>
        <translation>Plantilla de %1</translation>
    </message>
    <message>
        <source>No players in the national squad yet. Put it together under Squad → Selection.</source>
        <translation>Todavía no hay jugadores en la convocatoria de la selección. Configúrala en Plantilla → Selección.</translation>
    </message>
    <message>
        <source>Please choose your club first (Overview or Settings).</source>
        <translation>Elige primero tu club (Resumen o Ajustes).</translation>
    </message>
    <message>
        <source>Pool: %1 players (%2).</source>
        <translation>Grupo: %1 jugadores (%2).</translation>
    </message>
    <message>
        <source>🏆 &lt;b&gt;Best fit: %1&lt;/b&gt; — fills %2/%3 positions, median DWRS %4.</source>
        <translation>🏆 &lt;b&gt;Mejor encaje: %1&lt;/b&gt;: cubre %2/%3 posiciones, DWRS mediano %4.</translation>
    </message>
    <message>
        <source>&lt;b&gt;Filled positions:&lt;/b&gt; %1/%2 &amp;nbsp;·&amp;nbsp; &lt;b&gt;Median DWRS:&lt;/b&gt; %3 &amp;nbsp;·&amp;nbsp; &lt;b&gt;Avg. options per slot:&lt;/b&gt; %4</source>
        <translation>&lt;b&gt;Posiciones cubiertas:&lt;/b&gt; %1/%2 &amp;nbsp;·&amp;nbsp; &lt;b&gt;DWRS mediano:&lt;/b&gt; %3 &amp;nbsp;·&amp;nbsp; &lt;b&gt;Opciones medias por puesto:&lt;/b&gt; %4</translation>
    </message>
    <message>
        <source>⛔ &lt;b&gt;No suitable player at all&lt;/b&gt; for: %1 — you lack player types for this formation.</source>
        <translation>⛔ &lt;b&gt;Ningún jugador adecuado&lt;/b&gt; para: %1; te faltan tipos de jugador para esta formación.</translation>
    </message>
    <message>
        <source>⚠️ &lt;b&gt;Left empty in the best eleven&lt;/b&gt; (players exist but are needed elsewhere): %1</source>
        <translation>⚠️ &lt;b&gt;Vacío en el mejor once&lt;/b&gt; (hay jugadores, pero se necesitan en otro sitio): %1</translation>
    </message>
    <message>
        <source>&lt;b&gt;Only one option (no backup):&lt;/b&gt; %1</source>
        <translation>&lt;b&gt;Solo una opción (sin suplente):&lt;/b&gt; %1</translation>
    </message>
</context>
<context>
    <name>fm::TacticPitchWidget</name>
    <message>
        <source>No data</source>
        <translation>Sin datos</translation>
    </message>
    <message>
        <source>empty</source>
        <translation>vacío</translation>
    </message>
    <message>
        <source>IP: %1</source>
        <translation>CP: %1</translation>
    </message>
    <message>
        <source>OOP: %1</source>
        <translation>SP: %1</translation>
    </message>
    <message>
        <source>%1 empty: no player left</source>
        <translation>%1 vacío: no queda ningún jugador</translation>
    </message>
    <message>
        <source>%1 empty in possession</source>
        <translation>%1 vacío con posesión</translation>
    </message>
    <message>
        <source>%1 empty out of possession</source>
        <translation>%1 vacío sin posesión</translation>
    </message>
    <message>
        <source>IP %1 · OOP %2</source>
        <translation>CP %1 · SP %2</translation>
    </message>
</context>
<context>
    <name>fm::TrainingPlanPage</name>
    <message>
        <source>Training Plan</source>
        <translation>Plan de entrenamiento</translation>
    </message>
    <message>
        <source>Tactic:</source>
        <translation>Táctica:</translation>
    </message>
    <message>
        <source>🔄 Refresh</source>
        <translation>🔄 Actualizar</translation>
    </message>
    <message>
        <source>Recompute squad, roles and recommendations (e.g. after changing roles).</source>
        <translation>Recalcula la plantilla, los roles y las recomendaciones (p. ej., tras cambiar roles).</translation>
    </message>
    <message>
        <source>First team</source>
        <translation>Primer equipo</translation>
    </message>
    <message>
        <source>Second team</source>
        <translation>Filial</translation>
    </message>
    <message>
        <source>Name</source>
        <translation>Nombre</translation>
    </message>
    <message>
        <source>Age</source>
        <translation>Edad</translation>
    </message>
    <message>
        <source>Position</source>
        <translation>Posición</translation>
    </message>
    <message>
        <source>Training role</source>
        <translation>Rol de entrenamiento</translation>
    </message>
    <message>
        <source>Training methods (in order)</source>
        <translation>Métodos de entrenamiento (en orden)</translation>
    </message>
    <message>
        <source>Role selectable from &lt;i&gt;positions ∩ tactic&lt;/i&gt; (saved). Method order = biggest DWRS gain first; rehab methods are not suggested. Click a column header to sort.</source>
        <translation>Rol seleccionable de &lt;i&gt;posiciones ∩ táctica&lt;/i&gt; (guardado). Orden de los métodos = mayor ganancia de DWRS primero; no se proponen métodos de recuperación. Haz clic en una cabecera de columna para ordenar.</translation>
    </message>
    <message>
        <source>⚠️ No club set. Pick &apos;My club&apos; under Settings → Club so your squad is shown.</source>
        <translation>⚠️ No hay club definido. Elige &apos;Mi club&apos; en Ajustes → Club para que se muestre tu plantilla.</translation>
    </message>
    <message>
        <source>nothing worth training</source>
        <translation>nada que merezca entrenarse</translation>
    </message>
    <message>
        <source>no role in this tactic</source>
        <translation>ningún rol en esta táctica</translation>
    </message>
</context>
<context>
    <name>fm::TrainingProfileEditor</name>
    <message>
        <source>always</source>
        <translation>siempre</translation>
    </message>
    <message>
        <source>Explosive</source>
        <translation>Explosivos</translation>
    </message>
    <message>
        <source>Strength</source>
        <translation>Fuerza</translation>
    </message>
    <message>
        <source>Technical</source>
        <translation>Técnica</translation>
    </message>
    <message>
        <source>Mental</source>
        <translation>Mental</translation>
    </message>
    <message>
        <source>Character</source>
        <translation>Carácter</translation>
    </message>
    <message>
        <source>Band</source>
        <translation>Banda</translation>
    </message>
    <message>
        <source>Fully trainable until</source>
        <translation>Totalmente entrenable hasta</translation>
    </message>
    <message>
        <source>Locked from</source>
        <translation>Bloqueado desde</translation>
    </message>
    <message>
        <source>Weight</source>
        <translation>Peso</translation>
    </message>
    <message>
        <source>Mentoring only</source>
        <translation>Solo aprendizaje</translation>
    </message>
    <message>
        <source>Add band</source>
        <translation>Añadir banda</translation>
    </message>
    <message>
        <source>Remove band</source>
        <translation>Quitar banda</translation>
    </message>
    <message>
        <source>Attribute</source>
        <translation>Atributo</translation>
    </message>
    <message>
        <source>Import …</source>
        <translation>Importar …</translation>
    </message>
    <message>
        <source>Export …</source>
        <translation>Exportar …</translation>
    </message>
    <message>
        <source>Restore standard</source>
        <translation>Restaurar estándar</translation>
    </message>
    <message>
        <source>Top value: always trainable</source>
        <translation>Valor máximo: siempre entrenable</translation>
    </message>
    <message>
        <source>do not train</source>
        <translation>no entrenar</translation>
    </message>
    <message>
        <source>New band %1</source>
        <translation>Nueva banda %1</translation>
    </message>
    <message>
        <source>Band %1</source>
        <translation>Banda %1</translation>
    </message>
    <message>
        <source>Import training profile</source>
        <translation>Importar perfil de entrenamiento</translation>
    </message>
    <message>
        <source>Training profile (*.json)</source>
        <translation>Perfil de entrenamiento (*.json)</translation>
    </message>
    <message>
        <source>The file is not a valid training profile.</source>
        <translation>El archivo no es un perfil de entrenamiento válido.</translation>
    </message>
    <message>
        <source>Imported. Apply with “Save”.</source>
        <translation>Importado. Aplícalo con “Guardar”.</translation>
    </message>
    <message>
        <source>Export training profile</source>
        <translation>Exportar perfil de entrenamiento</translation>
    </message>
    <message>
        <source>Exported.</source>
        <translation>Exportado.</translation>
    </message>
    <message>
        <source>The file could not be written.</source>
        <translation>No se pudo escribir el archivo.</translation>
    </message>
</context>
<context>
    <name>fm::TransfersPage</name>
    <message>
        <source>Loans &amp; Sales</source>
        <translation>Cesiones y ventas</translation>
    </message>
    <message>
        <source>Manages the surplus players for the selected tactic — players who made neither the first eleven nor the B-, second- or youth team. Tick the boxes, optionally enter a new club, then save.</source>
        <translation>Gestiona los jugadores sobrantes para la táctica seleccionada: los que no entraron ni en el once inicial ni en el equipo B, la filial o el equipo juvenil. Marca las casillas, introduce si quieres un club nuevo y guarda.</translation>
    </message>
    <message>
        <source>Tactic:</source>
        <translation>Táctica:</translation>
    </message>
    <message>
        <source>To loan out (promising talents)</source>
        <translation>Para ceder (talentos prometedores)</translation>
    </message>
    <message>
        <source>For sale / release</source>
        <translation>En venta / rescindir</translation>
    </message>
    <message>
        <source>Name</source>
        <translation>Nombre</translation>
    </message>
    <message>
        <source>Age</source>
        <translation>Edad</translation>
    </message>
    <message>
        <source>Best DWRS (Role)</source>
        <translation>Mejor DWRS (rol)</translation>
    </message>
    <message>
        <source>Det</source>
        <translation>Det</translation>
    </message>
    <message>
        <source>Wor</source>
        <translation>Sac</translation>
    </message>
    <message>
        <source>Transfer</source>
        <translation>Traspaso</translation>
    </message>
    <message>
        <source>Loan</source>
        <translation>Cesión</translation>
    </message>
    <message>
        <source>New Club</source>
        <translation>Club nuevo</translation>
    </message>
    <message>
        <source>Save all changes in this list</source>
        <translation>Guardar todos los cambios de esta lista</translation>
    </message>
    <message>
        <source>Please choose your club first (Overview or Settings).</source>
        <translation>Elige primero tu club (Resumen o Ajustes).</translation>
    </message>
    <message>
        <source>%1 (%2)</source>
        <translation>%1 (%2)</translation>
    </message>
    <message>
        <source>Transfers</source>
        <translation>Traspasos</translation>
    </message>
    <message>
        <source>No changes to save.</source>
        <translation>No hay cambios que guardar.</translation>
    </message>
    <message>
        <source>%1 player records saved.</source>
        <translation>%1 registros de jugadores guardados.</translation>
    </message>
</context>
<context>
    <name>fm::UpdateDialog</name>
    <message>
        <source>Update available</source>
        <translation>Actualización disponible</translation>
    </message>
    <message>
        <source>Test version %1 is available</source>
        <translation>La versión de prueba %1 está disponible</translation>
    </message>
    <message>
        <source>Version %1 is available</source>
        <translation>La versión %1 está disponible</translation>
    </message>
    <message>
        <source>You are using version %1.</source>
        <translation>Estás usando la versión %1.</translation>
    </message>
    <message>
        <source>What&apos;s new</source>
        <translation>Novedades</translation>
    </message>
    <message>
        <source>No release notes for this version.</source>
        <translation>No hay notas para esta versión.</translation>
    </message>
    <message>
        <source>The download opens the release page in your browser. Install the new version as usual; your saves and settings stay as they are.</source>
        <translation>La descarga abre la página de la publicación en tu navegador. Instala la nueva versión como siempre; tus partidas y ajustes se conservan.</translation>
    </message>
    <message>
        <source>Skip this version</source>
        <translation>Omitir esta versión</translation>
    </message>
    <message>
        <source>No notice at startup for this version. A newer one is shown again.</source>
        <translation>Sin aviso al iniciar para esta versión. Una versión más reciente se volverá a mostrar.</translation>
    </message>
    <message>
        <source>Later</source>
        <translation>Más tarde</translation>
    </message>
    <message>
        <source>Download</source>
        <translation>Descargar</translation>
    </message>
    <message>
        <source>Check for updates?</source>
        <translation>¿Buscar actualizaciones?</translation>
    </message>
    <message>
        <source>Should %1 check for new versions at startup?</source>
        <translation>¿Debe %1 buscar nuevas versiones al iniciar?</translation>
    </message>
    <message>
        <source>It only asks GitHub for the latest version number. No data about you, your saves or your players is sent, and nothing is installed automatically. You can change this at any time under Settings → Saves.</source>
        <translation>Solo se pide a GitHub el número de la última versión. No se envía ningún dato sobre ti, tus partidas ni tus jugadores, y no se instala nada automáticamente. Puedes cambiarlo en cualquier momento en Ajustes → Partidas.</translation>
    </message>
    <message>
        <source>Check for updates</source>
        <translation>Buscar actualizaciones</translation>
    </message>
    <message>
        <source>Don&apos;t check</source>
        <translation>No buscar</translation>
    </message>
</context>
<context>
    <name>fm::WelcomeWizard</name>
    <message>
        <source>Welcome</source>
        <translation>Bienvenida</translation>
    </message>
    <message>
        <source>Set up your save</source>
        <translation>Configura tu partida</translation>
    </message>
    <message numerus="yes">
        <source>The first players are in (%n players). With a few details the Analyzer knows which squad is yours and how you play. Everything can be changed later under Settings, and you can find this assistant at any time under Help → Welcome assistant.</source>
        <translation>
            <numerusform>Ya están dentro los primeros jugadores (%n jugador). Con unos pocos datos, el analizador sabe qué plantilla es la tuya y cómo juegas. Todo se puede cambiar después en Ajustes, y este asistente lo encuentras siempre en Ayuda → Asistente de bienvenida.</numerusform>
            <numerusform>Ya están dentro los primeros jugadores (%n jugadores). Con unos pocos datos, el analizador sabe qué plantilla es la tuya y cómo juegas. Todo se puede cambiar después en Ajustes, y este asistente lo encuentras siempre en Ayuda → Asistente de bienvenida.</numerusform>
        </translation>
    </message>
    <message>
        <source>Club</source>
        <translation>Club</translation>
    </message>
    <message>
        <source>Tactics and squad</source>
        <translation>Tácticas y plantilla</translation>
    </message>
    <message>
        <source>Colours</source>
        <translation>Colores</translation>
    </message>
    <message>
        <source>Don&apos;t show again</source>
        <translation>No volver a mostrar</translation>
    </message>
    <message>
        <source>Closes the assistant for this save. You can open it again from Help → Welcome assistant.</source>
        <translation>Cierra el asistente para esta partida. Puedes volver a abrirlo desde Ayuda → Asistente de bienvenida.</translation>
    </message>
    <message>
        <source>Back</source>
        <translation>Atrás</translation>
    </message>
    <message>
        <source>Next</source>
        <translation>Siguiente</translation>
    </message>
    <message>
        <source>Which club do you manage?</source>
        <translation>¿Qué club diriges?</translation>
    </message>
    <message>
        <source>Overview, Best XI, signing advice and training plan work with this club. The club with the most imported players is listed first.</source>
        <translation>El resumen, el Mejor XI, los consejos de fichajes y el plan de entrenamiento trabajan con este club. El club con más jugadores importados aparece primero.</translation>
    </message>
    <message>
        <source>full club name (for the header)</source>
        <translation>nombre completo del club (para la cabecera)</translation>
    </message>
    <message>
        <source>stadium name</source>
        <translation>nombre del estadio</translation>
    </message>
    <message>
        <source>Second Team:</source>
        <translation>Filial:</translation>
    </message>
    <message>
        <source>Full club name (display):</source>
        <translation>Nombre completo del club (visualización):</translation>
    </message>
    <message>
        <source>Stadium:</source>
        <translation>Estadio:</translation>
    </message>
    <message>
        <source>Club country (3-letter code):</source>
        <translation>País del club (código de 3 letras):</translation>
    </message>
    <message>
        <source>Choose logo (PNG)…</source>
        <translation>Elegir escudo (PNG)…</translation>
    </message>
    <message>
        <source>Remove</source>
        <translation>Quitar</translation>
    </message>
    <message>
        <source>Club logo:</source>
        <translation>Escudo del club:</translation>
    </message>
    <message>
        <source>follow live</source>
        <translation>seguir en directo</translation>
    </message>
    <message>
        <source>While the analyzer is open, it reads the save again every time the game saves, autosaves included.</source>
        <translation>Mientras el analizador está abierto, vuelve a leer la partida cada vez que el juego guarda, también en los guardados automáticos.</translation>
    </message>
    <message>
        <source>Choose .fm file</source>
        <translation>Elegir archivo .fm</translation>
    </message>
    <message>
        <source>Browse …</source>
        <translation>Examinar …</translation>
    </message>
    <message>
        <source>Game save:</source>
        <translation>Partida del juego:</translation>
    </message>
    <message>
        <source>Choose save</source>
        <translation>Elegir partida</translation>
    </message>
    <message>
        <source>Saves (*.fm);;All files (*)</source>
        <translation>Partidas (*.fm);;Todos los archivos (*)</translation>
    </message>
    <message>
        <source>What is this for?</source>
        <translation>¿Para qué sirve?</translation>
    </message>
    <message>
        <source>The second team (for example the reserves or U23) counts as part of your own squad, for loans and the youth XI among others. Club name, stadium and logo appear in the window header. The club country drives the domestic filter in scouting and the trained-at-club rules of squad registration. The code is the three-letter nation code from the game.</source>
        <translation>La filial (por ejemplo el equipo reserva o el Sub-23) cuenta como parte de tu propia plantilla, entre otras cosas para las cesiones y el XI juvenil. El nombre del club, el estadio y el escudo aparecen en la cabecera de la ventana. El país del club controla el filtro nacional del ojeo y las reglas de formados en el club de la inscripción de la plantilla. El código es el código de nación de tres letras del juego.</translation>
    </message>
    <message>
        <source>Favourite Tactics</source>
        <translation>Tácticas favoritas</translation>
    </message>
    <message>
        <source>Primary Tactic:</source>
        <translation>Táctica principal:</translation>
    </message>
    <message>
        <source>Secondary Tactic:</source>
        <translation>Táctica secundaria:</translation>
    </message>
    <message>
        <source>Preselected on Overview, Line-up, Squad and Transfers. The primary one sets the roles on the Development page. You create your own tactics under Tactics.</source>
        <translation>Preseleccionadas en Resumen, Alineación, Plantilla y Traspasos. La principal fija los roles en la página de Progresión. Tus propias tácticas las creas en Tácticas.</translation>
    </message>
    <message>
        <source>In and out of possession</source>
        <translation>Con posesión y sin posesión</translation>
    </message>
    <message>
        <source>In-possession share:</source>
        <translation>Parte con posesión:</translation>
    </message>
    <message>
        <source>What does the share mean?</source>
        <translation>¿Qué significa la parte?</translation>
    </message>
    <message>
        <source>Every tactic has an in-possession and an out-of-possession line-up. A player&apos;s value is this share of their in-possession role plus the rest of their out-of-possession role. At 50 % both count the same; above that, possession counts more.</source>
        <translation>Cada táctica tiene una alineación con posesión y otra sin posesión. El valor de un jugador es esta parte de su rol con posesión más el resto de su rol sin posesión. Con un 50 % ambos cuentan igual; por encima, cuenta más la fase con posesión.</translation>
    </message>
    <message>
        <source>Squad registration</source>
        <translation>Inscripción de la plantilla</translation>
    </message>
    <message>
        <source>Default (no restriction)</source>
        <translation>Predeterminado (sin restricción)</translation>
    </message>
    <message>
        <source>Champions League / Europa League / Conference League</source>
        <translation>Champions League / Europa League / Conference League</translation>
    </message>
    <message>
        <source>League:</source>
        <translation>Liga:</translation>
    </message>
    <message>
        <source>European competition:</source>
        <translation>Competición europea:</translation>
    </message>
    <message>
        <source>What does this do?</source>
        <translation>¿Qué hace esto?</translation>
    </message>
    <message>
        <source>As soon as a competition requires a squad list, the Analyzer marks players trained in the nation and at the club and offers the registration assistant. &apos;Default&apos; has no restriction: every player is eligible.</source>
        <translation>En cuanto una competición exige una lista de inscritos, el analizador marca a los jugadores formados en el país y en el club y ofrece el asistente de inscripción. &apos;Predeterminado&apos; no tiene restricción: cualquier jugador puede jugar.</translation>
    </message>
    <message>
        <source>Night (dark)</source>
        <translation>Noche (oscuro)</translation>
    </message>
    <message>
        <source>Day (light)</source>
        <translation>Día (claro)</translation>
    </message>
    <message>
        <source>Club / colour preset:</source>
        <translation>Club / preajuste de colores:</translation>
    </message>
    <message>
        <source>Mode:</source>
        <translation>Modo:</translation>
    </message>
    <message>
        <source>The preset colours the header, buttons and selection in the club colours. The base colours stay neutral. Finer adjustments are under Settings → Design.</source>
        <translation>El preajuste colorea la cabecera, los botones y la selección con los colores del club. Los colores base siguen siendo neutros. Los ajustes más finos están en Ajustes → Diseño.</translation>
    </message>
    <message>
        <source>What else there is</source>
        <translation>Qué más hay</translation>
    </message>
    <message>
        <source>More settings</source>
        <translation>Más ajustes</translation>
    </message>
    <message>
        <source>The settings also hold the national team (unlocks national management), portraits and crests from the game&apos;s graphics folder and, under Import, following an FM27 save live. Under DWRS weights and Squad and analysis you adjust how roles are rated and squads are built.</source>
        <translation>Los ajustes también incluyen la selección nacional (desbloquea la gestión de la selección), los retratos y escudos de la carpeta de gráficos del juego y, en Importación, el seguimiento en directo de una partida de FM27. En Pesos DWRS y en Plantilla y análisis ajustas cómo se valoran los roles y cómo se forman las plantillas.</translation>
    </message>
    <message>
        <source>Custom</source>
        <translation>Personalizado</translation>
    </message>
    <message>
        <source>%1 (own)</source>
        <translation>%1 (propio)</translation>
    </message>
    <message>
        <source>Keep current colours</source>
        <translation>Mantener los colores actuales</translation>
    </message>
    <message>
        <source>Done</source>
        <translation>Hecho</translation>
    </message>
    <message>
        <source>The details could not be saved. The save keeps its previous state.

%1</source>
        <translation>No se pudieron guardar los datos. La partida conserva su estado anterior.

%1</translation>
    </message>
    <message>
        <source>Choose club logo</source>
        <translation>Elegir escudo del club</translation>
    </message>
    <message>
        <source>Images (*.png *.jpg *.jpeg *.bmp);;All files (*)</source>
        <translation>Imágenes (*.png *.jpg *.jpeg *.bmp);;Todos los archivos (*)</translation>
    </message>
    <message>
        <source>Club logo</source>
        <translation>Escudo del club</translation>
    </message>
    <message>
        <source>The file could not be loaded as an image.</source>
        <translation>No se pudo cargar el archivo como imagen.</translation>
    </message>
    <message>
        <source>The logo could not be saved.
%1</source>
        <translation>No se pudo guardar el escudo.
%1</translation>
    </message>
    <message>
        <source>The logo could not be removed.
%1</source>
        <translation>No se pudo quitar el escudo.
%1</translation>
    </message>
    <message>
        <source>(no logo)</source>
        <translation>(sin escudo)</translation>
    </message>
</context>
<context>
    <name>fm::WhatsNewDialog</name>
    <message>
        <source>What&apos;s new</source>
        <translation>Novedades</translation>
    </message>
    <message>
        <source>New in version %1</source>
        <translation>Novedades de la versión %1</translation>
    </message>
    <message>
        <source>No release notes for this version.</source>
        <translation>No hay notas de la versión para esta versión.</translation>
    </message>
    <message>
        <source>Don&apos;t show again after updates</source>
        <translation>No volver a mostrar</translation>
    </message>
    <message>
        <source>Help → What&apos;s new still shows the changes. Can be switched back on under Settings → Saves → Updates.</source>
        <translation>Ayuda → Novedades sigue mostrando los cambios. Se puede volver a activar en Ajustes → Partidas → Actualizaciones.</translation>
    </message>
    <message>
        <source>Close</source>
        <translation>Cerrar</translation>
    </message>
</context>
</TS>
