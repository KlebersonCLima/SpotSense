import type { RealtimeChannel, RealtimePostgresChangesPayload } from '@supabase/supabase-js'
import type { Vaga } from '@spotsense/shared'

export type MudancaVagaPayload = RealtimePostgresChangesPayload<Vaga>

interface Opcoes {
  /** Quando informado, escuta apenas as vagas deste estacionamento. */
  estacionamentoId?: string
  onChange: (payload: MudancaVagaPayload) => void
  /**
   * Chamado quando a conexão volta (reconexão do canal ou aba visível de novo).
   * As mudanças ocorridas enquanto a conexão estava fora não são reenviadas pelo
   * Realtime, então quem usa deve recarregar os dados aqui.
   */
  aoReconectar?: () => void
}

/** Escuta alterações em tblvagas via Supabase Realtime enquanto o componente estiver montado. */
export function useVagasRealtime({ estacionamentoId, onChange, aoReconectar }: Opcoes) {
  const client = useSupabaseClient()
  let channel: RealtimeChannel | null = null
  let jaInscrito = false

  function aoMudarVisibilidade() {
    if (document.visibilityState === 'visible') aoReconectar?.()
  }

  onMounted(() => {
    channel = client
      .channel(`tblvagas:${estacionamentoId ?? 'all'}:${Math.random().toString(36).slice(2)}`)
      .on(
        'postgres_changes',
        {
          event: '*',
          schema: 'public',
          table: 'tblvagas',
          ...(estacionamentoId ? { filter: `estacionamento_id=eq.${estacionamentoId}` } : {}),
        },
        payload => onChange(payload as MudancaVagaPayload),
      )
      .subscribe((situacao) => {
        if (situacao !== 'SUBSCRIBED') return
        // A primeira inscrição acompanha a carga inicial; as seguintes são reconexões.
        if (jaInscrito) aoReconectar?.()
        jaInscrito = true
      })

    document.addEventListener('visibilitychange', aoMudarVisibilidade)
  })

  onBeforeUnmount(() => {
    document.removeEventListener('visibilitychange', aoMudarVisibilidade)
    if (channel) client.removeChannel(channel)
  })
}
