# Bangla staged relation curriculum v0.2 — data-03

Status: own-written rows only; Bangla owner-unreviewed.
Condition 8: no borrowed corpus. Curriculum as a concept is prior art and is
not claimed as an invention; only these rows and their stage split are ours.

Purpose: isolate what changes at each stage. If every slot varies at once, a
correct answer does not show which relation was learned.

## Stage A — object only

Frame stays fixed; only the object changes.

Train:
- মা: এটা বই। শিশু: বই।
- মা: এটা কলম। শিশু: কলম।
- মা: এটা কাপ। শিশু: কাপ।
- মা: এটা বল। শিশু: বল।

Held out:
- মা: এটা চাবি। শিশু: চাবি।
- মা: এটা ছাতা। শিশু: ছাতা।

## Stage B — verb only

Object stays fixed; only the action changes.

Train:
- মা: বই পড়ো। শিশু: বই পড়ি।
- মা: বই ধরো। শিশু: বই ধরি।
- মা: বই রাখো। শিশু: বই রাখি।
- মা: বই দাও। শিশু: বই দিই।

Held out:
- মা: বই খোলো। শিশু: বই খুলি।
- মা: বই বন্ধ করো। শিশু: বই বন্ধ করি।

## Stage C — postposition only

People and action stay fixed; only the relation marker changes.

Train:
- মা: বলটা টেবিলে রাখো। শিশু: বলটা টেবিলে রাখি।
- মা: বলটা টেবিলের নিচে রাখো। শিশু: বলটা টেবিলের নিচে রাখি।
- মা: বলটা বাক্সে রাখো। শিশু: বলটা বাক্সে রাখি।
- মা: বলটা বাক্সের পাশে রাখো। শিশু: বলটা বাক্সের পাশে রাখি।

Held out:
- মা: বলটা চেয়ারের পেছনে রাখো। শিশু: বলটা চেয়ারের পেছনে রাখি।
- মা: বলটা দরজার কাছে রাখো। শিশু: বলটা দরজার কাছে রাখি।

## Stage D — negation and question

The base relation stays fixed; polarity or question form changes.

Train:
- মা: তুমি কি বই পড়ছ? শিশু: হ্যাঁ, আমি বই পড়ছি।
- মা: তুমি কি বল খেলছ? শিশু: না, আমি বল খেলছি না।
- মা: তুমি কি পানি খাচ্ছ? শিশু: হ্যাঁ, আমি পানি খাচ্ছি।
- মা: তুমি কি ছবি আঁকছ? শিশু: না, আমি ছবি আঁকছি না।

Held out:
- মা: তুমি কি গান শুনছ? শিশু: হ্যাঁ, আমি গান শুনছি।
- মা: তুমি কি চিঠি লিখছ? শিশু: না, আমি চিঠি লিখছি না।

## Counts and falsifier

- Train rows: 16 (4 per stage).
- Held-out rows: 8 (2 per stage).
- Held-out rows are physically separate and must not appear in train.
- Falsifier: any exact held-out row found in train, any duplicate row, or a
  stage changing more than its named slot invalidates a generalisation claim
  from this file.
- Report kappa, debt, and state-bits separately; do not merge them into one
  score.
