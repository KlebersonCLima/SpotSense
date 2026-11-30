# SpotSense — arquitetura dos arquivos

## Árvore principal

```
SpotSense/
├── apps/web/                      Site (Nuxt 3 + TypeScript + Nuxt UI v3)
│   ├── pages/                     Rotas: index, login, confirm, estacionamentos/ (lista e [id])
│   ├── layouts/                   default (header + sidebar/barra inferior) e auth
│   ├── components/
│   │   ├── layout/                AppHeader, AppSidebar, NavegacaoInferior, AppLogo
│   │   ├── dashboard/             OccupancyRing (indicador de ocupação)
│   │   ├── estacionamentos/       EstacionamentoCard, EstacionamentoFormModal
│   │   ├── vagas/                 MapaEstacionamento, VagaSlot, GerenciadorVagas,
│   │   │                          AtividadeVagas, DispositivoModal, CarTopView
│   │   ├── auth/                  LoginForm
│   │   └── common/                StatCard, OccupancyBar, EmptyState, ConfirmModal, PageHeader
│   ├── composables/               Estado e lógica: useAuth, useEstacionamentos, useVagas,
│   │                              useVagasRealtime, useDispositivos, useServices
│   ├── services/                  Acesso ao Supabase: estacionamentos, vagas, dispositivos
│   ├── middleware/                autenticacao.global.ts (proteção de rotas no modo estático)
│   ├── utils/                     errors, format, navigation, spots
│   ├── assets/css/main.css        Design system (tokens --ss-*)
│   └── nuxt.config.ts             Configuração (modo local e modo estático/GitHub Pages)
│
├── packages/shared/               Tipos de domínio e tipos gerados do banco (database.types.ts)
│
├── supabase/
│   ├── migrations/                Esquema SQL: tabelas tbl*, índices, RLS, triggers, funções
│   ├── functions/iot-situacao-vaga/   Edge Function (Deno) que recebe os dados do ESP32
│   ├── seed.sql                   Dados iniciais
│   └── config.toml                Configuração do Supabase local
│
├── firmware/
│   ├── comum/SensorVaga/          Lógica do sensor (mediana, calibração, histerese) — usada pelo UNO e ESP32
│   ├── esp32/                     Firmware definitivo (Wi-Fi + HTTPS); secrets.example.h
│   ├── uno/                       Protótipo com Arduino UNO (imprime a situação na USB)
│   └── ponte/ponte_serial.py      Leva a situação do UNO até o servidor
│
├── docs/                          arquitetura.md, contexto.md, guia-de-apresentacao.md
└── .github/workflows/pages.yml    Publicação automática no GitHub Pages
```

## Camadas do site

```
pages  →  components  →  composables  →  services  →  Supabase
telas     peças visuais   estado/lógica    consultas     banco
```

Cada camada só conversa com a imediatamente inferior.

## Fluxo do dado IoT

```
HC-SR04 → ESP32 → (HTTPS + token) → Edge Function → PostgreSQL → Realtime → useVagasRealtime → tela
```

## Banco de dados

| Tabela | Conteúdo |
|---|---|
| `tblestacionamentos` | Estacionamentos (com dono) |
| `tblvagas` | Número, tipo (`simulada`/`fisica`), situação (`livre`/`ocupada`) |
| `tbldispositivosiot` | Dispositivos vinculados a vagas físicas (hash do token) |
| `tblhistoricovagas` | Mudanças de situação e origem (`manual`/`sensor`) |

Regras no banco: RLS por dono; *trigger* que impede alterar vaga física fora do servidor; *trigger* de histórico; função `registrar_dispositivo_iot` que gera o token e guarda só o hash.

## Onde procurar cada coisa

| Quero ver... | Arquivo |
|---|---|
| Como o sensor decide | `firmware/comum/SensorVaga/src/SensorVaga.cpp` |
| Envio por Wi-Fi | `firmware/esp32/src/main.cpp` |
| O "porteiro" (validação do token) | `supabase/functions/iot-situacao-vaga/index.ts` |
| Tabelas, regras e segurança | `supabase/migrations/20261104180000_schema_inicial.sql` |
| Tempo real no site | `apps/web/composables/useVagasRealtime.ts` |
| Consultas ao banco | `apps/web/services/*.service.ts` |
| Mapa de vagas | `apps/web/components/vagas/MapaEstacionamento.vue` |
| Publicação | `.github/workflows/pages.yml` |

Documentação mais detalhada: `docs/arquitetura.md` e `docs/guia-de-apresentacao.md`.
