# =============================================================
# Autômato produto Mineiro × Ouro
# =============================================================


# Alfabeto
alfabeto = {
    "Perambular",
    "Avistar",
    "Desviar",
    "Cavar",
    "Transportar",
}

# Definição dos estados
estados = {
    "P0": "(m0,o0)",
    "P1": "(m1,o1)",
    "P2": "(m6,o4)",
    "P3": "(m2,o2)",
    "P4": "(m3,o3)",
    "P5": "(m1,o0)",
}

# Função de transição
transicoes = {
    ("P0", "Perambular"): "P0",
    ("P0", "Avistar"): "P1",
    ("P1", "Perambular"): "P1",
    ("P1", "Desviar"): "P2",
    ("P1", "Cavar"): "P3",
    ("P2", "Perambular"): "P5",
    ("P3", "Perambular"): "P3",
    ("P3", "Transportar"): "P4",
    ("P4", "Perambular"): "P0",
    ("P5", "Perambular"): "P5",
    ("P5", "Avistar"): "P1",
}

# Estado inicial
inicial = "P0"

# Estados finais
finais = {"P4"}

# Função que processa as palavras do alfabeto
def processar(entrada):
    estado_atual = inicial
    print("Estado inicial:", estado_atual, estados[estado_atual])
    # 3 casos
    for simbolo in entrada:
        # Caso 1: símbolo não pertence ao alfabeto
        if simbolo not in alfabeto:
            print("Símbolo inválido:", simbolo)
            return False
        destino = transicoes.get((estado_atual, simbolo))
        # Caso 2: transição que não existe no escopo
        if destino is None:
            print(
                f"Transição inexistente: "
                f"{estado_atual} --{simbolo}--> ?"
            )
            return False

        estado_atual = destino
        print(
            f"--{simbolo}--> {estado_atual} "
            f"{estados[estado_atual]}"
        )
    # Caso 3: fim da fita, aceita se, e somente se, o estado for final
    if estado_atual in finais:
        print("Palavra ACEITA!")
        return True
    else:
        print("Palavra REJEITADA!")
        return False


# =============================================================
# MAIN
# =============================================================

# Conjunto de Testes (Total: 12, 6 ACEITAM e 6 REJEITAM)
testes = [
    # ---------- ACEITAS ----------
    # Caminho mínimo até o estado final
    ("Teste 1", ["Avistar", "Cavar", "Transportar"]),

    # Desvio de obstáculo (P1 -> P2 -> P5) e retorno ao avistamento
    ("Teste 2", ["Avistar", "Desviar", "Perambular",
                 "Avistar", "Cavar", "Transportar"]),

    # Duas entregas seguidas: usa o ciclo P4 -> P0
    ("Teste 3", ["Avistar", "Cavar", "Transportar", "Perambular",
                 "Avistar", "Cavar", "Transportar"]),

    # Laço em P0, dois desvios e retorno por P5 -> P1
    ("Teste 4", ["Perambular", "Perambular", "Avistar",
                 "Desviar", "Perambular", "Avistar", "Desviar",
                 "Perambular", "Avistar", "Cavar", "Transportar"]),

    # Percurso longo: laços em P0, P1, P3, entrega, retorno, desvio e nova entrega
    ("Teste 5", ["Perambular", "Avistar", "Perambular", "Cavar",
                 "Perambular", "Transportar", "Perambular", "Perambular",
                 "Avistar", "Desviar", "Perambular", "Avistar",
                 "Cavar", "Perambular", "Transportar"]),

    # Desvio com laço em P5 (espera após o desvio) e retorno ao avistamento
    ("Teste 6", ["Avistar", "Desviar", "Perambular", "Perambular",
                 "Avistar", "Cavar", "Transportar"]),

    # ---------- REJEITADAS ----------
    # Entrega realizada, mas a palavra termina em P0 (não final)
    ("Teste 7", ["Avistar", "Cavar", "Transportar", "Perambular"]),

    # Transição inexistente em P4: não é possível transportar duas vezes seguidas
    ("Teste 8", ["Avistar", "Cavar", "Transportar", "Transportar"]),

    # Transição inexistente em P2: não é possível cavar durante o desvio
    ("Teste 9", ["Avistar", "Desviar", "Cavar"]),

    # Percurso válido, mas termina em P5 (não final)
    ("Teste 10", ["Avistar", "Desviar", "Perambular", "Perambular"]),

    # Símbolo inválido no meio de uma palavra que seguia correta
    ("Teste 11", ["Avistar", "Cavar", "Fugir", "Transportar"]),

    # Fita vazia: nenhum evento ocorre e P0 não é final
    ("Teste 12", []),
]

# Imprimir resultado
for nome, entrada in testes:
    print(f"\n--- {nome} ---")
    resultado = processar(entrada)

    if resultado:
        print(f"{nome} foi ACEITO!")
    else:
        print(f"{nome} foi REJEITADO!")

# Obs: Claude Code e ChatGPT foram usados para revisão de código e para
# a detecção de possíveis falhas ou inconsistências, principalmente nas
# seções (estados, alfabeto, transições e o conjunto de testes).