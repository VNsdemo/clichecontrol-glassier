# Instruções do projeto

## Objetivo
Construir o Clichê Control como aplicativo desktop nativo da PP Print, usando C++ e o framework Glassier.

## Regra de reconstrução
A implementação antiga do Clichê Control é apenas referência funcional. Não reutilizar código, componentes, endpoints, modelos, scripts, arquitetura, banco de dados ou estrutura técnica da versão anterior. Preservar somente processos, regras de negócio, requisitos e conhecimento operacional.

## Glassier
- `external/Glassier` é um submódulo Git apontando para o repositório oficial.
- Não editar nem copiar arquivos do framework para a aplicação.
- Implementar a aplicação em `Apps/ClicheControl`.
- Para atualizar o framework, alterar o ponteiro do submódulo conscientemente e registrar a revisão.
- Respeitar a licença e os termos definidos pelo autor do Glassier.

## Tecnologia
- C++26, Clang, CMake 3.28+, Ninja e Vulkan.
- Usar os componentes e convenções nativas do Glassier; não criar uma camada React, HTML ou CSS.
- Windows é a plataforma inicial de desenvolvimento.
- Interface em português brasileiro e identidade visual PP Print.
- Manter a lógica de domínio separada da composição visual e da camada de persistência.

## Produto e domínio
Consultar `Docs/PRODUCT_SCOPE.md` e `Docs/DOMAIN_RULES.md` antes de implementar fluxos operacionais.
Não inventar regras físicas, permissões ou efeitos de movimentações. Quando um detalhe afetar a operação ou integridade dos registros e não estiver documentado, registrar a dúvida na especificação.

## Persistência e integrações
A arquitetura de dados, autenticação, sincronização e integração DBFTP será desenhada novamente. Não presumir migração de banco anterior nem reaproveitar seu esquema. Definir os requisitos antes de escolher e implementar essas tecnologias.

## Qualidade
- Cada módulo deve ter critérios de aceite e testes de domínio.
- Não declarar build ou testes como concluídos sem executá-los.
- Não misturar alterações no submódulo com mudanças da aplicação.
- Manter documentação das decisões arquiteturais relevantes.
