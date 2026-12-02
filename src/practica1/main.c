import pyautogui
import pynput.mouse as mouse
import pynput.keyboard as keyboard
import cv2
import numpy as np
import time

mouse_controller = mouse.Controller()
keyboard_controller = keyboard.Controller()

SCREEN_W, SCREEN_H = pyautogui.size()

# Botones
boton_atacar_principal = cv2.imread("boton_atacar.png")
boton_buscar = cv2.imread("boton_buscar_batalla.png")
boton_confirmar = cv2.imread("boton_confirmar_ejercito.png")
boton_siguiente = cv2.imread("boton_siguiente.png")

# Tropas
globo_icon = cv2.imread("globo.png")
dragon_icon = cv2.imread("dragon.png")
reina_icon = cv2.imread("reina.png")
principe_icon = cv2.imread("principe.png")
centinela_icon = cv2.imread("centinela.png")

# Hechizos
rabia_icon = cv2.imread("rabia.png")
hielo_icon = cv2.imread("hielo.png")


def clamp(x, y):
    """Evita que el cursor salga de la pantalla"""
    x = max(5, min(SCREEN_W - 5, x))
    y = max(5, min(SCREEN_H - 5, y))
    return int(x), int(y)


def clickear(imagen, nombre, threshold=0.4):
    screenshot = pyautogui.screenshot()
    screenshot.save("pantalla.png")
    pantalla = cv2.imread("pantalla.png")
    resultado = cv2.matchTemplate(pantalla, imagen, cv2.TM_CCOEFF_NORMED)
    _, maximo, _, coord = cv2.minMaxLoc(resultado)
    if maximo > threshold:
        x, y = coord
        x, y = clamp(x + 50, y + 15)
        mouse_controller.position = (x, y)
        mouse_controller.click(mouse.Button.left, 1)
        print(f"✓ {nombre}")
        return True
    print(f"✗ {nombre}")
    return False

def detectar_borde_aldea():
    """Detecta el rectángulo de la aldea (estructuras) y genera línea de despliegue en un lateral"""
    screenshot = pyautogui.screenshot()
    screenshot.save("pantalla.png")
    img = cv2.imread("pantalla.png")
    hsv = cv2.cvtColor(img, cv2.COLOR_BGR2HSV)

    # El pasto es verde: todo lo que NO sea verde es "estructura"
    lower_green = np.array([35, 30, 30])
    upper_green = np.array([90, 255, 255])
    mask_pasto = cv2.inRange(hsv, lower_green, upper_green)
    mask_estructuras = cv2.bitwise_not(mask_pasto)

    # Limitar a la zona central de la pantalla (ignorar UI de arriba/abajo)
    h, w = mask_estructuras.shape
    mask_estructuras[0:int(h*0.05), :] = 0       # topbar
    mask_estructuras[int(h*0.85):, :] = 0        # botonera inferior

    ys, xs = np.where(mask_estructuras == 255)
    if len(xs) == 0:
        return [], (w // 2, h // 2)

    x_min, x_max = np.min(xs), np.max(xs)
    y_min, y_max = np.min(ys), np.max(ys)

    # Lado izquierdo de la aldea, desplazado hacia afuera (pasto)
    margen = 90
    linea_x = max(x_min - margen, 10)

    n = 15
    camino = []
    for i in range(n):
        t = i / (n - 1)
        y = y_min + (y_max - y_min) * t
        camino.append(clamp(linea_x, y))

    cx = (x_min + x_max) // 2
    cy = (y_min + y_max) // 2

    return camino, clamp(cx, cy)


def seleccionar_icono(icono, threshold=0.4):
    screenshot = pyautogui.screenshot()
    screenshot.save("pantalla.png")
    pantalla = cv2.imread("pantalla.png")
    resultado = cv2.matchTemplate(pantalla, icono, cv2.TM_CCOEFF_NORMED)
    _, maximo, _, coord = cv2.minMaxLoc(resultado)
    if maximo > threshold:
        x, y = coord
        return clamp(x + 30, y + 15)
    return None


def desplegar_linea_rapido(icono, nombre, puntos, offset_x=0):
    """Spam rápido de despliegue a lo largo de la línea recta"""
    print(f"Desplegando {nombre}...")

    pos_icono = seleccionar_icono(icono)
    if pos_icono is None:
        print(f"✗ {nombre} no encontrado en pantalla")
        return

    for punto in puntos:
        mouse_controller.position = pos_icono
        mouse_controller.click(mouse.Button.left, 1)
        time.sleep(0.05)

        x, y = punto
        x, y = clamp(x + offset_x, y)
        mouse_controller.position = (x, y)
        mouse_controller.click(mouse.Button.left, 1)
        time.sleep(0.08)

    print(f"✓ {nombre} desplegados")


def desplegar_heroes(puntos):
    print("Desplegando héroes...")

    heroes = [("Reina", reina_icon), ("Príncipe", principe_icon)]
    centro_idx = len(puntos) // 2
    centro = puntos[centro_idx] if puntos else (SCREEN_W // 2, SCREEN_H // 2)

    for nombre, heroe in heroes:
        pos_icono = seleccionar_icono(heroe, threshold=0.4)
        if pos_icono:
            mouse_controller.position = pos_icono
            mouse_controller.click(mouse.Button.left, 1)
            time.sleep(0.2)

            x, y = centro
            x, y = clamp(x - 60, y)
            mouse_controller.position = (x, y)
            mouse_controller.click(mouse.Button.left, 1)
            time.sleep(0.3)
            print(f"✓ {nombre} desplegado")
        else:
            print(f"✗ {nombre} no encontrado")


def desplegar_centinela(puntos):
    print("Desplegando Centinela...")

    pos_icono = seleccionar_icono(centinela_icon, threshold=0.4)
    if pos_icono:
        mouse_controller.position = pos_icono
        mouse_controller.click(mouse.Button.left, 1)
        time.sleep(0.2)

        centro = puntos[len(puntos)//2] if puntos else (SCREEN_W // 2, SCREEN_H // 2)
        x, y = centro
        x, y = clamp(x - 90, y)
        mouse_controller.position = (x, y)
        mouse_controller.click(mouse.Button.left, 1)
        time.sleep(0.3)
        print("✓ Centinela desplegado")
    else:
        print("✗ Centinela no encontrado")


def lanzar_rabias_limitadas(puntos_ejercito, max_rabias=4, intervalo=6):
    print("Lanzando Rabias (máx 4)...")

    if not puntos_ejercito:
        return

    n = len(puntos_ejercito)
    indices = [int(n * f) for f in [0.2, 0.4, 0.6, 0.8]][:max_rabias]

    for i, idx in enumerate(indices):
        pos_icono = seleccionar_icono(rabia_icon, threshold=0.4)
        if pos_icono is None:
            print("Rabia agotada o no encontrada, deteniendo")
            break

        mouse_controller.position = pos_icono
        mouse_controller.click(mouse.Button.left, 1)
        time.sleep(0.2)

        x, y = puntos_ejercito[idx]
        x, y = clamp(x + 60, y)
        mouse_controller.position = (x, y)
        mouse_controller.click(mouse.Button.left, 1)
        print(f"✓ Rabia {i+1}/{max_rabias} lanzada en {x}, {y}")

        if i < len(indices) - 1:
            time.sleep(intervalo)


def lanzar_hielos_limitados(centro_aldea, max_hielos=3, intervalo=7):
    print("Lanzando Hielos (máx 3) hacia el centro...")

    cx, cy = centro_aldea
    offsets = [(0, 0), (-40, 30), (40, -30)][:max_hielos]

    for i, (ox, oy) in enumerate(offsets):
        pos_icono = seleccionar_icono(hielo_icon, threshold=0.4)
        if pos_icono is None:
            print("Hielo agotado o no encontrado, deteniendo")
            break

        mouse_controller.position = pos_icono
        mouse_controller.click(mouse.Button.left, 1)
        time.sleep(0.2)

        x, y = clamp(cx + ox, cy + oy)
        mouse_controller.position = (x, y)
        mouse_controller.click(mouse.Button.left, 1)
        print(f"✓ Hielo {i+1}/{max_hielos} lanzado en {x}, {y}")

        if i < len(offsets) - 1:
            time.sleep(intervalo)


def activar_habilidad_centinela():
    print("Activando habilidad Centinela (Q)...")
    keyboard_controller.press('q')
    time.sleep(0.1)
    keyboard_controller.release('q')


# FLUJO PRINCIPAL
for batalla in range(20):
    print(f"\n=== Batalla {batalla+1} ===")

    clickear(boton_atacar_principal, "Atacar principal")
    time.sleep(1)
    clickear(boton_buscar, "Buscar batalla")
    time.sleep(1)
    clickear(boton_confirmar, "Confirmar ejército")
    time.sleep(3)

    puntos_linea, centro_aldea = detectar_linea_recta_verde()

    if len(puntos_linea) >= 5:
        print(f"Línea recta detectada: {len(puntos_linea)} puntos")

        desplegar_linea_rapido(globo_icon, "Globos", puntos_linea, offset_x=-20)
        desplegar_linea_rapido(dragon_icon, "Dragones", puntos_linea, offset_x=20)
        desplegar_heroes(puntos_linea)
        desplegar_centinela(puntos_linea)

        print("Esperando 10 segundos antes de rabias...")
        time.sleep(10)
        lanzar_rabias_limitadas(puntos_linea, max_rabias=4, intervalo=6)

        print("Preparando hielos...")
        time.sleep(2)
        lanzar_hielos_limitados(centro_aldea, max_hielos=3, intervalo=7)

        activar_habilidad_centinela()

        print("Batalla en progreso...")
        time.sleep(90)
    else:
        print("Sin zona válida, skip")
        clickear(boton_siguiente, "Siguiente")
        time.sleep(3)

print("\n✓ Completado")