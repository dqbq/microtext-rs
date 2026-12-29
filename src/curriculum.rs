//! Stage-1 "learn to talk" curriculum: original template sentences,
//! Bangla + English, from letters to dialogue. Generated, not scraped.

const BN_NAMES: &[&str] = &[
    "রাহিম",
    "আমিনা",
    "সজিব",
    "মিতু",
    "করিম",
    "ফাতেমা",
    "আরিফ",
    "নুসরাত",
];
const EN_NAMES: &[&str] = &[
    "Rahim", "Amina", "Sajib", "Mitu", "Karim", "Fatema", "Arif", "Nusrat",
];
const BN_PLACES: &[&str] = &["ঢাকা", "গ্রাম", "স্কুল", "বাজার", "নদী", "বাড়ি", "মাঠ", "শহর"];
const EN_PLACES: &[&str] = &[
    "Dhaka",
    "the village",
    "school",
    "the market",
    "the river",
    "home",
    "the field",
    "the city",
];
const BN_THINGS: &[&str] = &["বই", "ভাত", "পানি", "চা", "ফুল", "গাছ", "মাছ", "দুধ"];
const EN_THINGS: &[&str] = &[
    "a book", "rice", "water", "tea", "a flower", "a tree", "fish", "milk",
];

pub fn generate(lines: usize) -> String {
    let mut out = String::new();
    // Stage A: letters and sounds
    out.push_str("অ আ ই ঈ উ ঊ ঋ এ ঐ ও ঔ\nক খ গ ঘ ঙ চ ছ জ ঝ ঞ\nট ঠ ড ঢ ণ ত থ দ ধ ন\nপ ফ ব ভ ম য র ল শ ষ স হ\n");
    out.push_str("a b c d e f g h i j k l m n o p q r s t u v w x y z\n");
    out.push_str("আমি তুমি সে আমরা তোমরা তারা\nI you he she we they\n");
    let mut i = 0usize;
    while out.lines().count() < lines {
        let n = BN_NAMES[i % BN_NAMES.len()];
        let e = EN_NAMES[i % EN_NAMES.len()];
        let p = BN_PLACES[(i / 3) % BN_PLACES.len()];
        let ep = EN_PLACES[(i / 3) % EN_PLACES.len()];
        let t = BN_THINGS[(i / 5) % BN_THINGS.len()];
        let et = EN_THINGS[(i / 5) % EN_THINGS.len()];
        match i % 8 {
            0 => out.push_str(&format!("আসসালামু আলাইকুম। আমার নাম {n}। তোমার নাম কী?\n")),
            1 => out.push_str(&format!("Hello. My name is {e}. What is your name?\n")),
            2 => out.push_str(&format!("{n} {p} যায়। {n} {t} খায়। {n} ভালো আছে।\n")),
            3 => out.push_str(&format!("{e} goes to {ep}. {e} eats {et}. {e} is well.\n")),
            4 => out.push_str(&format!(
                "তুমি কেমন আছো? আমি ভালো আছি। তুমি কোথায় যাও? আমি {p} যাই।\n"
            )),
            5 => out.push_str(&format!(
                "How are you? I am fine. Where do you go? I go to {ep}.\n"
            )),
            6 => out.push_str(&format!("এটা কী? এটা {t}। ওটা কী? ওটা {p}।\n")),
            _ => out.push_str(&format!(
                "What is this? This is {et}. Where is {e}? {e} is in {ep}.\n"
            )),
        }
        i += 1;
    }
    out
}
