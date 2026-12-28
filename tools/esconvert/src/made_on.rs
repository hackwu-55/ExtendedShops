//! Which head a piece of the face was modelled on: the shared base head or, for most beards of a named character
//! (`cs_cal_beardstubble_...`), that character's own (docs/notes/dressing.md).

use crate::field::{Field, V3};

const FACE_PIECES: [&str; 8] = [
    "beard",
    "mustache",
    "chingoatee",
    "brows",
    "eyebrows",
    "lashes",
    "teethaccsgrills",
    "piercing",
];

/// Where the piece's kind stands in its name: 0 without a character before it, None for anything but a face piece.
fn kind_at(name: &str) -> Option<usize> {
    let mut at = 0;
    for word in name.split('_') {
        if FACE_PIECES.iter().any(|k| word.starts_with(k)) {
            return Some(at);
        }
        at += word.len() + 1;
    }
    None
}

/// A piece fitted to its own body's lead or character too, not only to the other lead (the mod's list:
/// `is_face_piece_model` in src/fit/convert_files.cpp, the two must agree).
pub fn is_face_piece(name: &str) -> bool {
    kind_at(name).is_some()
}

pub fn is_face_piercing(name: &str) -> bool {
    kind_at(name).is_some_and(|at| name[at..].starts_with("piercing"))
}

/// The name of a face piece starts with a character's (`cs_cal`): that character's head may be the one it lies on.
pub fn is_a_characters_face_piece(name: &str) -> bool {
    kind_at(name).is_some_and(|at| at > 0)
}

/// The head models of the character a face piece is named after, among all of `heads`.
pub fn heads_of_its_character<'a>(name: &str, heads: &'a str) -> Vec<&'a str> {
    let Some(at) = kind_at(name).filter(|at| *at > 0) else {
        return Vec::new();
    };
    let start = match &name[..at] {
        // the leads' heads do not carry their names
        "cs_lucia_" => "player_story000_00_head_".to_string(),
        "cs_jason_" => "player_story000_01_head_".to_string(),
        who => format!("{who}head_"),
    };
    heads.lines().filter(|h| h.starts_with(&start)).collect()
}

/// How far the points lie from the skin of the head a field starts from (median, metres); None far away from it.
pub fn distance_to(field: &Field, points: &[V3]) -> Option<f64> {
    let mut far: Vec<f64> = points
        .iter()
        .filter_map(|p| field.src_signed(p))
        .map(f64::abs)
        .collect();
    far.sort_by(f64::total_cmp);
    far.get(far.len() / 2).copied()
}

/// The character's own head only where the piece clearly lies on it: of 27 measured beards the right head was at least
/// three times nearer (12-28), other pieces lie about as near to both.
pub fn is_clearly_nearer(own: f64, base: f64) -> bool {
    own < 0.5 * base
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn pieces_on_the_face_are_told_by_their_name() {
        for name in [
            "beardbox_mr1_000_curly_l02_m_full",
            "mustachechevron_mr1_000_straight_l04_p_full",
            "chingoatee_mr1_000_straight_l02_n_full",
            "cs_cal_beardstubble_mr1_000_straight_l04_m_full",
            "cs_brian_heder_eyebrowsangle_mr1_000_long_m_full",
        ] {
            assert!(is_face_piece(name) && !is_face_piercing(name), "{name}");
        }
        assert!(is_face_piercing(
            "piercinginvlipmulti_fr1_001_regular_base_full"
        ));
        assert!(is_face_piercing(
            "cs_kiara_piercingshoop_fr1_002_nose_c_ws01_full"
        ));
        assert!(!is_face_piece("cs_cal_hairmullet_mr1_000_full"));
        assert!(!is_face_piece("bodypiercingnavel_fr1_000_full"));
    }

    #[test]
    fn a_characters_piece_leads_to_the_characters_head() {
        let of = |name| heads_of_its_character(name, crate::HEAD_MODELS);
        assert_eq!(
            of("cs_cal_beardstubble_mr1_000_straight_l04_m_full"),
            ["cs_cal_head_mr1_cau_000_m_full"]
        );
        assert_eq!(
            of("cs_jason_beardstubble_mr1_000_straight_l02_n_full"),
            ["player_story000_01_head_mr1_cau_000_m"]
        );
        assert_eq!(of("cs_donnie_beardstache_mr1_000_straight_l04_n").len(), 2);
        assert!(of("beardbox_mr1_000_curly_l02_m_full").is_empty());
    }

    #[test]
    fn a_piece_goes_by_its_characters_head_only_where_it_lies_on_it() {
        assert!(is_clearly_nearer(0.05, 5.02)); // Cal's stubble
        assert!(!is_clearly_nearer(5.46, 0.15)); // Billy's goatee
        assert!(!is_clearly_nearer(0.20, 0.26));
    }
}
