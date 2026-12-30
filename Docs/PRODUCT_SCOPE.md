# Escopo funcional — Clichê Control

Este documento inicia a especificação funcional da nova aplicação.

## O que será preservado

Somente conhecimento do produto e da operação da PP Print:
- processos de recebimento, guarda, consulta, retirada e devolução de clichês;
- regras de identificação, localização e rastreabilidade;
- fluxos e permissões de operadores e administradores;
- cadastro e conferência de artes;
- importação e conferência de dados DBFTP;
- requisitos operacionais e problemas observados na rotina.

## O que será refeito

Toda a implementação técnica será nova: interface, arquitetura, persistência, integrações, serviços, testes, empacotamento e distribuição.

## Restrições conhecidas

- Não criar módulo de OP. O número da OP pode ser registrado como informação de uma movimentação.
- Papéis iniciais: operador e administrador.
- A área de artes permanece restrita à administração.
- O identificador A4 conhecido é `9972 - A 4`.
- Movimentações conhecidas: Recebido, Guardado, Colado, Em máquina, Descolado e Outro.

## Próxima etapa de especificação

Detalhar entidades, estados, invariantes, permissões e fluxos ponta a ponta antes de implementar persistência e telas operacionais.
