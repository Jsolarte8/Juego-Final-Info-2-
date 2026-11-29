# Integracion de interfaz y logica

La ventana es propietaria del controlador mediante QObject. La escena observa exclusivamente el estado del controlador, consulta las casillas visibles y dibuja en orden de profundidad. El temporizador de simulacion se detiene al pausar. El temporizador visual solo se activa durante la partida o una transicion. Los controles se traducen a EstadoDeTeclado y las reglas permanecen en logica/.

Los cinco bancos y los mapas se mantienen en recursos.qrc. Los diez sonidos existentes se incorporan desde interfaz-sonido. El paquete grafico aprobado se incorpora mediante recursos_graficos.qrc separado; no se reemplaza recursos.qrc. La vista carga los nueve atlas y recorta una sola vez los cuadros de 96 x 96 con anclaje (48,88). Mientras no se incorpore el paquete de PNG, hay marcadores provisionales. Las texturas, anclajes y rutas no deben cambiarse sin revisar los recursos aprobados.

Controles: WASD, Espacio, E, Tab y Escape. La libreta pausa la simulacion. Los acertijos reciben y descartan respuestas por senales del controlador.

Pendientes: incorporar los archivos graficos binarios aprobados, verificar la posicion y escala de la decoracion, validar la jugabilidad completa y medir el rendimiento en Release. No se han medido aun 60 FPS.
