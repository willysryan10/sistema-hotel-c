const ANDARES = 3;
const QUARTOS = 4;
const tipos = [[1, 1, 2, 2], [2, 3, 3, 1], [3, 2, 1, 3]];
const preco = [0, 100, 150, 250];
const nomeTipo = ["", "Simples", "Duplo", "Luxo"];

let hospedes = [];
let ocupado;
let codHospede;
let diariasHospedagem;
let valorHospedagem;
let totalReservas;
let totalFinalizadas;
let reservasPorTipo;
let arrecadado;

function novoEstado() {
  ocupado = Array.from({ length: ANDARES }, () => Array(QUARTOS).fill(0));
  codHospede = Array.from({ length: ANDARES }, () => Array(QUARTOS).fill(0));
  diariasHospedagem = Array.from({ length: ANDARES }, () => Array(QUARTOS).fill(0));
  valorHospedagem = Array.from({ length: ANDARES }, () => Array(QUARTOS).fill(0));
  totalReservas = 0;
  totalFinalizadas = 0;
  reservasPorTipo = [0, 0, 0, 0];
  arrecadado = 0;
}

novoEstado();

function mostrar(texto) {
  document.getElementById("saida").textContent = texto;
}

function numeroQuarto(a, q) {
  return (a + 1) * 100 + (q + 1);
}

function posicao(numero) {
  return [Math.floor(numero / 100) - 1, numero % 100 - 1];
}

function validarQuarto(numero) {
  if (!Number.isInteger(numero) || numero < 100) {
    return null;
  }
  const pos = posicao(numero);
  if (pos[0] < 0 || pos[0] >= ANDARES || pos[1] < 0 || pos[1] >= QUARTOS) {
    return null;
  }
  return pos;
}

function moeda(valor) {
  return "R$ " + valor.toFixed(2).replace(".", ",");
}

function cadastrar() {
  const codigo = parseInt(document.getElementById("h-codigo").value, 10);
  const nome = document.getElementById("h-nome").value.trim();
  const cpf = document.getElementById("h-cpf").value.trim();
  const fone = document.getElementById("h-fone").value.trim();

  if (!Number.isInteger(codigo) || codigo <= 0) {
    mostrar("Código inválido. Use um número maior que zero.");
    return;
  }
  if (hospedes.some(function (h) { return h.codigo === codigo; })) {
    mostrar("Já existe hóspede com o código " + codigo + ".");
    return;
  }
  if (nome === "" || cpf === "") {
    mostrar("Nome e CPF são obrigatórios.");
    return;
  }

  hospedes.push({ codigo: codigo, nome: nome, cpf: cpf, telefone: fone });
  mostrar("Hóspede cadastrado com sucesso.\nCódigo: " + codigo + "\nNome: " + nome + "\nCPF: " + cpf + "\nTelefone: " + fone);
}

function consultar() {
  const linhas = ["Quarto   Andar   Tipo         Diária      Situação"];
  let ocupados = 0;
  let livres = 0;

  for (let a = 0; a < ANDARES; a++) {
    for (let q = 0; q < QUARTOS; q++) {
      const situacao = ocupado[a][q] ? "Ocupado" : "Disponível";
      linhas.push(
        String(numeroQuarto(a, q)).padEnd(9) +
        String(a + 1).padEnd(8) +
        nomeTipo[tipos[a][q]].padEnd(13) +
        moeda(preco[tipos[a][q]]).padEnd(12) +
        situacao
      );
      if (ocupado[a][q]) {
        ocupados++;
      } else {
        livres++;
      }
    }
  }

  linhas.push("");
  linhas.push("Total de quartos: " + (ANDARES * QUARTOS) + " | Ocupados: " + ocupados + " | Disponíveis: " + livres);
  mostrar(linhas.join("\n"));
}

function reservar() {
  const codigo = parseInt(document.getElementById("r-codigo").value, 10);
  const numero = parseInt(document.getElementById("r-quarto").value, 10);
  const dias = parseInt(document.getElementById("r-diarias").value, 10);
  const hospede = hospedes.find(function (h) { return h.codigo === codigo; });
  const pos = validarQuarto(numero);

  if (!hospede) {
    mostrar("Hóspede não encontrado. Cadastre o hóspede primeiro.");
    return;
  }
  if (!pos) {
    mostrar("Quarto inexistente. Use números como 101, 203 ou 304.");
    return;
  }
  if (ocupado[pos[0]][pos[1]]) {
    mostrar("Quarto " + numero + " ocupado. Reserva não realizada.");
    return;
  }
  if (!Number.isInteger(dias) || dias <= 0) {
    mostrar("Quantidade de diárias inválida.");
    return;
  }

  const tipo = tipos[pos[0]][pos[1]];
  const total = dias * preco[tipo];
  ocupado[pos[0]][pos[1]] = 1;
  codHospede[pos[0]][pos[1]] = codigo;
  diariasHospedagem[pos[0]][pos[1]] = dias;
  valorHospedagem[pos[0]][pos[1]] = total;
  totalReservas++;
  reservasPorTipo[tipo]++;

  mostrar("Reserva confirmada.\nHóspede: " + hospede.nome + "\nQuarto: " + numero + "\nTipo: " + nomeTipo[tipo] + "\nDiárias: " + dias + "\nValor previsto: " + moeda(total));
}

function checkout() {
  const op = parseInt(document.getElementById("ch-op").value, 10);
  const numero = parseInt(document.getElementById("ch-quarto").value, 10);
  const pos = validarQuarto(numero);

  if (!pos) {
    mostrar("Quarto inexistente.");
    return;
  }
  if (!ocupado[pos[0]][pos[1]]) {
    mostrar("Quarto " + numero + " livre. Não há hospedagem ativa.");
    return;
  }

  const codigo = codHospede[pos[0]][pos[1]];
  const hospede = hospedes.find(function (h) { return h.codigo === codigo; });
  const linhas = [
    "Hóspede: " + (hospede ? hospede.nome : "Não encontrado"),
    "Quarto: " + numero + " | Andar: " + (pos[0] + 1),
    "Tipo: " + nomeTipo[tipos[pos[0]][pos[1]]],
    "Diárias: " + diariasHospedagem[pos[0]][pos[1]],
    "Valor calculado: " + moeda(valorHospedagem[pos[0]][pos[1]])
  ];

  if (op === 1) {
    arrecadado += valorHospedagem[pos[0]][pos[1]];
    totalFinalizadas++;
    ocupado[pos[0]][pos[1]] = 0;
    codHospede[pos[0]][pos[1]] = 0;
    diariasHospedagem[pos[0]][pos[1]] = 0;
    valorHospedagem[pos[0]][pos[1]] = 0;
    linhas.push("Checkout realizado. Quarto liberado.");
  } else {
    linhas.push("Consulta realizada. Nenhuma alteração foi feita.");
  }

  mostrar(linhas.join("\n"));
}

function relatorio() {
  let ocupados = 0;
  let livres = 0;

  for (let a = 0; a < ANDARES; a++) {
    for (let q = 0; q < QUARTOS; q++) {
      if (ocupado[a][q]) {
        ocupados++;
      } else {
        livres++;
      }
    }
  }

  const linhas = [
    "=== Relatório do hotel ===",
    "Quartos cadastrados: " + (ANDARES * QUARTOS),
    "Quartos ocupados: " + ocupados,
    "Quartos disponíveis: " + livres,
    "Reservas realizadas: " + totalReservas,
    "Hospedagens finalizadas: " + totalFinalizadas,
    "Valor total arrecadado: " + moeda(arrecadado)
  ];

  if (totalReservas === 0) {
    linhas.push("Tipo mais reservado: nenhuma reserva realizada.");
  } else {
    let melhor = 1;
    for (let i = 2; i <= 3; i++) {
      if (reservasPorTipo[i] > reservasPorTipo[melhor]) {
        melhor = i;
      }
    }
    linhas.push("Tipo mais reservado: " + nomeTipo[melhor] + " (" + reservasPorTipo[melhor] + " reservas)");
  }

  mostrar(linhas.join("\n"));
}

function limpar() {
  hospedes = [];
  novoEstado();
  mostrar("Dados reiniciados. Cadastre um hóspede para começar.");
}
