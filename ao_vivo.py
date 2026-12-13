#!/usr/bin/env python3
"""Mapa ao vivo: recompila e roda o programa toda vez que um .c, .h ou a
entrada mudar, e serve a pasta para o mapa (mapa/index.html) se atualizar.

Uso (na pasta do projeto):
    python3 ao_vivo.py              # usa exemplo.txt
    python3 ao_vivo.py minha.txt    # usa outra entrada
Depois abra http://localhost:8000/mapa/ no navegador.
Precisa de gcc no PATH. So usa a biblioteca padrao do Python.
"""
import functools
import glob
import http.server
import os
import shutil
import subprocess
import sys
import threading
import time
import webbrowser

PASTA = os.path.dirname(os.path.abspath(__file__))
ENTRADA = os.path.join(PASTA, sys.argv[1] if len(sys.argv) > 1 else "exemplo.txt")
MAPA = os.path.join(PASTA, "mapa")
EXE = os.path.join(MAPA, "dijkstra_mapa" + (".exe" if os.name == "nt" else ""))
PORTA = 8000


def escreve(nome, texto):
    with open(os.path.join(MAPA, nome), "w", encoding="utf-8") as f:
        f.write(texto)


def assinatura():
    arquivos = glob.glob(os.path.join(PASTA, "*.c")) + glob.glob(os.path.join(PASTA, "*.h")) + [ENTRADA]
    return tuple(sorted((a, os.path.getmtime(a)) for a in arquivos if os.path.exists(a)))


def roda():
    fontes = [os.path.join(PASTA, f) for f in ("main.c", "Grafo.c", "caderninho.c")]
    cmd = ["gcc", "-Wall", "-std=c99", "-DMAPA", "-o", EXE] + fontes
    comp = subprocess.run(cmd, capture_output=True, text=True)
    shutil.copyfile(ENTRADA, os.path.join(MAPA, "entrada_atual.txt"))
    if comp.returncode != 0:
        escreve("passos.txt", "#ERRO compilacao\n" + comp.stderr)
        print("Erro de compilacao (veja o mapa ou o terminal):\n" + comp.stderr)
        return
    saida_tmp = os.path.join(MAPA, "saida_tmp.txt")
    with open(ENTRADA, encoding="utf-8") as f, open(saida_tmp, "wb") as out:
        env = dict(os.environ, CADERNINHO_SEM_ARQUIVO="1")  # nao mexe no arquivo do depurador
        proc = subprocess.Popen([EXE], stdin=f, stdout=out, stderr=subprocess.DEVNULL, env=env, cwd=PASTA)
        try:
            codigo = proc.wait(timeout=3)
            aviso = "" if codigo == 0 else "\n#ERRO o programa terminou com codigo %d (acesso fora do vetor?)\n" % codigo
        except subprocess.TimeoutExpired:
            proc.kill()
            proc.wait()
            aviso = "\n#ERRO demorou mais de 3 s: laco infinito? (esqueceu de avancar algo?)\n"
    with open(saida_tmp, "rb") as f:
        saida = f.read(300000).decode("utf-8", "replace")
    os.remove(saida_tmp)
    saida += aviso
    escreve("passos.txt", saida)
    print(time.strftime("%H:%M:%S"), "mapa atualizado")


def vigia():
    ultima = None
    while True:
        try:
            atual = assinatura()
            if atual != ultima:
                ultima = atual
                roda()
        except Exception as e:  # nao deixa o vigia morrer
            print("aviso:", e)
        time.sleep(0.7)


class Silencioso(http.server.SimpleHTTPRequestHandler):
    def log_message(self, *args):
        pass

    def end_headers(self):
        self.send_header("Cache-Control", "no-store")
        super().end_headers()


if __name__ == "__main__":
    if shutil.which("gcc") is None:
        sys.exit("Nao achei o gcc. Instale (ou rode no terminal onde voce compila) e tente de novo.")
    threading.Thread(target=vigia, daemon=True).start()
    handler = functools.partial(Silencioso, directory=PASTA)
    servidor = None
    for porta in range(PORTA, PORTA + 20):  # se a 8000 estiver ocupada, tenta a proxima
        try:
            servidor = http.server.ThreadingHTTPServer(("127.0.0.1", porta), handler)
            break
        except OSError:
            continue
    if servidor is None:
        sys.exit("Todas as portas de %d a %d estao ocupadas. Feche o outro ao_vivo.py (Ctrl+C) e tente de novo." % (PORTA, PORTA + 19))
    url = "http://localhost:%d/mapa/" % porta
    print("Mapa ao vivo em", url, " (Ctrl+C para parar)")
    try:
        webbrowser.open(url)
    except Exception:
        pass
    servidor.serve_forever()
