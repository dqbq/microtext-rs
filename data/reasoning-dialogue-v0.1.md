# Reasoning Dialogue v0.1 — data-09

Own-written Bangla + English reasoning dialogue. No borrowed corpus,
no prior curriculum text (Condition 8). Purpose: test cause relation,
not memorised object slots. Relation anchor follows data-02; held-out
combinations follow data-01; split/falsifier explicit per data-05.

## Train

1. Ma: "Mati veja keno?" Baccha: "Brishti hoyeche, tai mati veja."
2. Ma: "Why is the ground wet?" Child: "It rained, so the ground is wet."
3. Ma: "Gachh boro hocche keno?" Baccha: "Pani ar rod pacche, tai gachh boro hocche."
4. Ma: "Why is the plant growing?" Child: "It gets water and sun, so the plant is growing."
5. Ma: "Pet betha keno?" Baccha: "Beshi kheyechi, tai pet betha."
6. Ma: "Why does your stomach hurt?" Child: "I ate too much, so my stomach hurts."
7. Ma: "Alo jolche keno?" Baccha: "Switch diyechi, tai alo jolche."
8. Ma: "Why is the light on?" Child: "I pressed the switch, so the light is on."

## Held-out combinations (not in train)

1. Ma: "Brishti hole ki hobe?" Expected: "Mati veja hobe."
2. Ma: "What happens if it rains?" Expected: "The ground will be wet."
3. Ma: "Rod na pele gachh ki hobe?" Expected: "Gachh boro hobe na."
4. Ma: "Switch na dile alo ki hobe?" Expected: "Alo jolbe na."

## Falsifier

- Held-out direction reversed or cause/effect swapped
  (e.g. "mati veja, tai brishti hoyeche") = reasoning claim fails.
- Correct train answers with wrong held-out = memorisation, not reasoning.
- Shuffled-label control passing = dataset/harness invalid.

## Limits

Tiny hand-written set. Proves staged cause-relation structure only,
not real-world language competence. Report kappa, debt, state-bits
separately when used in harness evaluation.
