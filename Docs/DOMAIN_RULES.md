# Regras de domínio conhecidas

Este documento reúne conhecimento funcional já identificado. Ele orienta a especificação, mas não substitui a validação dos detalhes ainda não formalizados com a operação.

## Finalidade
O sistema controla a localização e a rastreabilidade física de clichês e suas pastas na PP Print.

## Perfis e acesso
- Perfis iniciais conhecidos: operador e administrador.
- A área de artes é restrita à administração.
- As permissões finais de cada ação devem ser definidas em uma matriz de acesso antes da implementação.

## Movimentações conhecidas
Os tipos operacionais identificados são:
- Recebido
- Guardado
- Colado
- Em máquina
- Descolado
- Outro

O número da OP pode ser registrado como dado associado a uma movimentação. Não criar um módulo independente de gestão de OP.

## Identificação e pesquisa
- O identificador conhecido para A4 é `9972 - A 4`.
- A pesquisa deve contemplar os conceitos de **Código do item** e **COBOL**.
- Não presumir prefixos ou padrões numéricos para códigos sem confirmação em dados reais.

## DBFTP
O DBFTP é uma fonte de dados de cadastro. A aplicação não deve alterar a planilha-fonte.
As regras detalhadas de importação, resolução de conflitos, precedência entre fontes, conferência física e exportação precisam ser formalizadas como critérios de aceite antes de implementar a integração.

## Linguagem e interface
- Usar a marca PP Print.
- Preferir os termos operacionais usados pelos funcionários.
- Não usar “acervo” como nome genérico para o conjunto de clichês.

## Pontos que exigem especificação
- Ciclo de vida de uma pasta e de cada clichê.
- Diferença entre localização física, estado operacional e histórico de movimentações.
- Campos obrigatórios e opcionais por tipo de movimentação.
- Regras para movimentações inválidas, reversões e correções.
- Tratamento de duplicidades e conflitos de identificação.
- Regras de conferência e auditoria física.
- Matriz de permissões de operador e administrador.
- Fluxo de importação DBFTP e critérios para aceitar, bloquear ou revisar cada alteração.
