//! Learn-to-talk curriculum, the way a child learns from its mother:
//! mother names and points, child repeats, mother gently corrects,
//! praise, daily routines, simple words before sentences, dialogue
//! turns throughout. Original template text, Bangla + English.

const BN_WORDS: &[(&str, &str)] = &[
    ("মা", "মা"),
    ("বাবা", "বাবা"),
    ("পানি", "পানি"),
    ("ভাত", "ভাত"),
    ("দুধ", "দুধ"),
    ("বই", "বই"),
    ("ফুল", "ফুল"),
    ("গাছ", "গাছ"),
    ("পাখি", "পাখি"),
    ("মাছ", "মাছ"),
    ("ঘর", "ঘর"),
    ("হাত", "হাত"),
];
const EN_WORDS: &[&str] = &[
    "mama", "papa", "water", "rice", "milk", "book", "flower", "tree", "bird", "fish", "home",
    "hand",
];
const BN_NAMES: &[&str] = &["রাহিম", "আমিনা", "সজিব", "মিতু", "করিম", "ফাতেমা"];
const EN_NAMES: &[&str] = &["Rahim", "Amina", "Sajib", "Mitu", "Karim", "Fatema"];

fn baby_try(word: &str) -> String {
    // A child's first try: first syllable-ish chunk, repeated.
    let head: String = word.chars().take(2).collect();
    format!("{head}... {head}")
}

pub fn generate(lines: usize) -> String {
    let mut out = String::new();
    // Stage 0: sounds, the way a mother coos back.
    out.push_str("মা: আ... আ... বাবু, আ বলো।\nবাবু: আ... আ...\nমা: খুব ভালো! আবার বলো, আ।\nবাবু: আ!\n");
    out.push_str("Mother: ba... ba... baby, say ba.\nBaby: ba... ba...\nMother: Very good! Say it again, ba.\nBaby: ba!\n");
    let mut i = 0usize;
    while out.lines().count() < lines {
        let (bn, _) = BN_WORDS[i % BN_WORDS.len()];
        let en = EN_WORDS[i % EN_WORDS.len()];
        let name = BN_NAMES[i % BN_NAMES.len()];
        let ename = EN_NAMES[i % EN_NAMES.len()];
        match i % 10 {
            // Naming: mother points, child repeats, praise.
            0 => out.push_str(&format!(
                "মা: দেখো বাবু, এটা {bn}। বলো, {bn}।\nবাবু: {}।\nমা: হ্যাঁ, {bn}! খুব সুন্দর বলেছ।\nবাবু: {bn}!\n",
                baby_try(bn))),
            1 => out.push_str(&format!(
                "Mother: Look baby, this is {en}. Say {en}.\nBaby: {en}...\nMother: Yes, {en}! Well done.\nBaby: {en}!\n")),
            // Wanting: child asks, mother gives and names the sentence.
            2 => out.push_str(&format!(
                "বাবু: মা, {bn}।\nমা: {bn} চাও? বলো, মা, আমাকে {bn} দাও।\nবাবু: মা, {bn} দাও।\nমা: এই নাও {bn}। লক্ষ্মী বাবু।\n")),
            3 => out.push_str(&format!(
                "Baby: Mama, {en}.\nMother: You want {en}? Say, Mama, give me {en}.\nBaby: Mama, give me {en}.\nMother: Here is {en}. Good baby.\n")),
            // Gentle correction.
            4 => out.push_str(&format!(
                "বাবু: মা, {} যাব।\nমা: না বাবু, বলো আমি {bn} দেখব।\nবাবু: আমি {bn} দেখব।\nমা: ঠিক বলেছ! আমি {bn} দেখব।\n",
                baby_try(bn))),
            // Questions and answers.
            5 => out.push_str(&format!(
                "মা: তোমার নাম কী?\nবাবু: আমার নাম {name}।\nমা: তুমি কেমন আছো?\nবাবু: আমি ভালো আছি, মা।\n")),
            6 => out.push_str(&format!(
                "Mother: What is your name?\nBaby: My name is {ename}.\nMother: How are you?\nBaby: I am fine, Mama.\n")),
            // Daily routine narration.
            7 => out.push_str(
                "মা: সকাল হয়েছে। ঘুম থেকে ওঠো। মুখ ধোও।\nবাবু: মা, ভাত খাব।\nমা: আগে হাত ধোও, তারপর ভাত খাও।\nবাবু: হাত ধুয়েছি। এখন ভাত দাও।\n"),
            8 => out.push_str(
                "Mother: It is morning. Wake up. Wash your face.\nBaby: Mama, I want rice.\nMother: Wash your hands first, then eat.\nBaby: I washed my hands. Give me rice now.\n"),
            // Counting together, fingers.
            _ => out.push_str(
                "মা: এক, দুই, তিন। বলো বাবু।\nবাবু: এক, দুই, তিন।\nমা: চার, পাঁচ। খুব ভালো!\nবাবু: চার, পাঁচ!\n"),
        }
        i += 1;
    }
    out
}
