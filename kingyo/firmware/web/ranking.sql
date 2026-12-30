-- ranking.sql — ウェブ版（web/ipad.html）の図鑑ランキング。Supabase の SQL Editor に全部貼って、1 回 Run する（もう一度流しても、記録は消えない）
-- ・表には直接さわれない。下の 2 つの関数だけを、だれでも呼べる
-- ・secret は遊ぶ人のブラウザが作る合言葉。ほかの人には返さない。名前は「色の番号＋数字」だけで、自由な文字は受け取らない
create table if not exists public.kingyo_scores (
  secret uuid primary key,
  name_a smallint not null check (name_a between 0 and 11),
  name_n smallint not null check (name_n between 1 and 999),
  cards bigint not null check (cards between 0 and 1099511627775),  -- 図鑑 40 種。ビット i が i+1 番目のカード
  n smallint not null check (n between 0 and 40),
  reached timestamptz not null default now()                        -- 今の数になった時刻（同じ数なら、早い人が上）
);
alter table public.kingyo_scores enable row level security;
revoke all on public.kingyo_scores from anon, authenticated;
create index if not exists kingyo_scores_order on public.kingyo_scores (n desc, reached, secret);

create or replace function public.kingyo_rank(p_secret uuid) returns json
language sql stable security definer set search_path = '' as $$
  with r as (select secret, name_a, name_n, n, row_number() over (order by n desc, reached, secret) as pos from public.kingyo_scores where n > 0)
  select json_build_object(
    'total', (select count(*) from r),
    'me', (select json_build_object('pos', pos, 'a', name_a, 'k', name_n, 'n', n) from r where secret = p_secret),
    'top', coalesce((select json_agg(json_build_object('pos', pos, 'a', name_a, 'k', name_n, 'n', n, 'me', secret = p_secret) order by pos) from r where pos <= 10), '[]'::json));
$$;

create or replace function public.kingyo_submit(p_secret uuid, p_a int, p_k int, p_cards bigint) returns json
language plpgsql security definer set search_path = '' as $$
begin
  if p_secret is null or p_a is null or p_k is null or p_cards is null or p_a not between 0 and 11 or p_k not between 1 and 999 or p_cards not between 0 and 1099511627775 then
    raise exception 'bad input';
  end if;
  if not exists (select 1 from public.kingyo_scores where secret = p_secret) and (select count(*) from public.kingyo_scores) >= 20000 then
    raise exception 'full';
  end if;
  -- 数はサーバーが数える。前に集めたカードは減らさない
  insert into public.kingyo_scores as s (secret, name_a, name_n, cards, n)
  values (p_secret, p_a, p_k, p_cards, bit_count(p_cards::bit(40)))
  on conflict (secret) do update set
    name_a = excluded.name_a, name_n = excluded.name_n, cards = s.cards | excluded.cards,
    n = bit_count((s.cards | excluded.cards)::bit(40)),
    reached = case when bit_count((s.cards | excluded.cards)::bit(40)) > s.n then now() else s.reached end;
  return public.kingyo_rank(p_secret);
end $$;

revoke all on function public.kingyo_rank(uuid), public.kingyo_submit(uuid, int, int, bigint) from public;
grant execute on function public.kingyo_rank(uuid), public.kingyo_submit(uuid, int, int, bigint) to anon, authenticated;
