#!/bin/sh
set -eu
time cc -O2 -std=c11 -Wall -Wextra -o teamchat teamchat.c -lsqlite3
rm -f /tmp/teamchat-test.db
export TEAMCHAT_DB=/tmp/teamchat-test.db
./teamchat init
./teamchat agent brainGAS coordinator
./teamchat agent prover mathematics
./teamchat agent auditor literature-audit
./teamchat room agi-lab "revolutionary invention: theorem-first"
./teamchat assign agi-lab prover "deepen F4 nonlinear extension"
./teamchat assign agi-lab auditor "audit every new formula, prior means drop"
./teamchat post agi-lab prover "F4 boundary debt is |A1|/3, proof sketch ready"
./teamchat post agi-lab auditor "checked: debt bound open, principle prior, keep theorem only"
./teamchat read agi-lab
./teamchat tasks agi-lab
./teamchat evolve agi-lab
./teamchat rooms
echo OK
cc -O2 -std=c11 -Wall -Wextra -o teamserver teamserver.c -lsqlite3
echo server-build-ok
cc -O2 -std=c11 -Wall -Wextra -o harness harness.c -lm
./harness
echo harness-ok
cc -O2 -std=c11 -Wall -Wextra -o falsify falsify.c
./falsify
echo falsify-ok
cc -O2 -std=c11 -Wall -Wextra -o size_measure size_measure.c
./size_measure
cc -O2 -std=c11 -Wall -Wextra -o synthetic_tasks synthetic_tasks.c
./synthetic_tasks
cc -O2 -std=c11 -Wall -Wextra -o schema_check schema_check.c -lsqlite3
./schema_check /tmp/teamchat-test.db
echo schema-check-ok
cc -O2 -std=c11 -Wall -Wextra -o perf_measure perf_measure.c
./perf_measure
echo perf-ok
cc -O2 -std=c11 -Wall -Wextra -o rational_verify rational_verify.c
./rational_verify
echo rational-verify-ok
cc -O2 -std=c11 -Wall -Wextra -o rational_prefix rational_prefix.c
./rational_prefix
cc -O2 -std=c11 -Wall -Wextra -o debt_residual_ceng01 debt_residual_ceng01.c && ./debt_residual_ceng01
cc -O2 -std=c11 -Wall -Wextra -o overlap_multiset_ceng01 overlap_multiset_ceng01.c && ./overlap_multiset_ceng01
cc -O2 -std=c11 -Wall -Wextra -o signed_q_ceng02 signed_q_ceng02.c
./signed_q_ceng02
cc -O2 -std=c11 -Wall -Wextra -o perf_two_offset_ceng07 perf_two_offset_ceng07.c
./perf_two_offset_ceng07
cc -O2 -std=c11 -Wall -Wextra -o perf_regime_sum_ceng08 perf_regime_sum_ceng08.c
./perf_regime_sum_ceng08
cc -O2 -std=c11 -Wall -Wextra -o overlap_factor_check_data03 overlap_factor_check_data03.c
./overlap_factor_check_data03
cc -O2 -std=c11 -Wall -Wextra -o perf_data_dependent_ceng09 perf_data_dependent_ceng09.c
./perf_data_dependent_ceng09 123456789 1024 200
./perf_data_dependent_ceng09 987654321 1024 200
cc -O2 -std=c11 -Wall -Wextra -o factor_tag_check_data08 factor_tag_check_data08.c
./factor_tag_check_data08
cc -O2 -std=c11 -Wall -Wextra -o overlap_norm_data06 overlap_norm_data06.c
./overlap_norm_data06
cc -O2 -std=c11 -Wall -Wextra -o utf8_strict_ceng05 utf8_strict_ceng05.c
./utf8_strict_ceng05
cc -O2 -std=c11 -Wall -Wextra -o stable_id_check_ceng03 stable_id_check_ceng03.c && ./stable_id_check_ceng03
cc -O2 -std=c11 -Wall -Wextra -o overflow_guard_ceng04 overflow_guard_ceng04.c
./overflow_guard_ceng04
cc -O2 -std=c11 -Wall -Wextra -o arg_guard_ceng06 arg_guard_ceng06.c && ./arg_guard_ceng06
cc -O2 -std=c11 -Wall -Wextra -o nonvacuity_gate_data11 nonvacuity_gate_data11.c
./nonvacuity_gate_data11
cc -O2 -std=c11 -Wall -Wextra -o seq_window_ceng02 seq_window_ceng02.c && ./seq_window_ceng02
cc -O2 -std=c11 -Wall -Wextra -o signed_offset_guard_ceng07 signed_offset_guard_ceng07.c && ./signed_offset_guard_ceng07
cc -O2 -std=c11 -Wall -Wextra -o manifest_row_shape_data02 manifest_row_shape_data02.c && ./manifest_row_shape_data02
cc -O2 -std=c11 -Wall -Wextra -o manifest_dup_data01 manifest_dup_data01.c && ./manifest_dup_data01
cc -O2 -std=c11 -Wall -Wextra -o split_range_policy_data04 split_range_policy_data04.c && ./split_range_policy_data04
cc -O2 -std=c11 -Wall -Wextra -o retry_budget_ceng08 retry_budget_ceng08.c && ./retry_budget_ceng08
cc -O2 -std=c11 -Wall -Wextra -o canonical_byte_form_data06 canonical_byte_form_data06.c && ./canonical_byte_form_data06
cc -O2 -std=c11 -Wall -Wextra -o path_canon_data03 path_canon_data03.c && ./path_canon_data03
cc -O2 -std=c11 -Wall -Wextra -o near_duplicate_data05 near_duplicate_data05.c && ./near_duplicate_data05
cc -O2 -std=c11 -Wall -Wextra -o verdict_class_ceng09 verdict_class_ceng09.c && ./verdict_class_ceng09
cc -O2 -std=c11 -Wall -Wextra -o lang_script_check_data08 lang_script_check_data08.c && ./lang_script_check_data08
cc -O2 -std=c11 -Wall -Wextra -o permutation_duplicate_data07 permutation_duplicate_data07.c && ./permutation_duplicate_data07
cc -O2 -std=c11 -Wall -Wextra -o target_leakage_data10 target_leakage_data10.c && ./target_leakage_data10
cc -O2 -std=c11 -Wall -Wextra -o interval_cover_ceng10 interval_cover_ceng10.c && ./interval_cover_ceng10
cc -O2 -std=c11 -Wall -Wextra -o waiver_scope_ceng01 waiver_scope_ceng01.c && ./waiver_scope_ceng01
cc -O2 -std=c11 -Wall -Wextra -o claim_boundary_audit06 claim_boundary_audit06.c && ./claim_boundary_audit06
cc -O2 -std=c11 -Wall -Wextra -o waiver_receipt_ceng05 waiver_receipt_ceng05.c && ./waiver_receipt_ceng05
cc -O2 -std=c11 -Wall -Wextra -o invisible_surface_data09 invisible_surface_data09.c && ./invisible_surface_data09
cc -O2 -std=c11 -Wall -Wextra -o surface_era_audit08 surface_era_audit08.c && ./surface_era_audit08
cc -O2 -std=c11 -Wall -Wextra -o token_bucket_ceng04 token_bucket_ceng04.c && ./token_bucket_ceng04
cc -O2 -std=c11 -Wall -Wextra -o review_question_audit07 review_question_audit07.c && ./review_question_audit07
cc -O2 -std=c11 -Wall -Wextra -o waiver_expiry_ceng03 waiver_expiry_ceng03.c && ./waiver_expiry_ceng03
cc -O2 -std=c11 -Wall -Wextra -o digit_script_gate_data11 digit_script_gate_data11.c && ./digit_script_gate_data11
cc -O2 -std=c11 -Wall -Wextra -o registry_coverage_audit02 registry_coverage_audit02.c && ./registry_coverage_audit02
cc -O2 -std=c11 -Wall -Wextra -o escape_guard_ceng02 escape_guard_ceng02.c && ./escape_guard_ceng02
cc -O2 -std=c11 -Wall -Wextra -o fencing_epoch_ceng07 fencing_epoch_ceng07.c && ./fencing_epoch_ceng07
cc -O2 -std=c11 -Wall -Wextra -o terminal_punct_gate_data07 terminal_punct_gate_data07.c && ./terminal_punct_gate_data07
cc -O2 -std=c11 -Wall -Wextra -o decision_vocab_audit09 decision_vocab_audit09.c && ./decision_vocab_audit09
cc -O2 -std=c11 -Wall -Wextra -o quorum_guard_ceng08 quorum_guard_ceng08.c && ./quorum_guard_ceng08
cc -O2 -std=c11 -Wall -Wextra -o orphan_sign_gate_data08 orphan_sign_gate_data08.c && ./orphan_sign_gate_data08
cc -O2 -std=c11 -Wall -Wextra -o rule_precedence_audit10 rule_precedence_audit10.c && ./rule_precedence_audit10
cc -O2 -std=c11 -Wall -Wextra -o composition_gate_data09 composition_gate_data09.c && ./composition_gate_data09
cc -O2 -std=c11 -Wall -Wextra -o rule_inventory_coverage_audit11 rule_inventory_coverage_audit11.c && ./rule_inventory_coverage_audit11
cc -O2 -std=c11 -Wall -Wextra -o dag_guard_ceng09 dag_guard_ceng09.c && ./dag_guard_ceng09
cc -O2 -std=c11 -Wall -Wextra -o generation_slot_ceng10 generation_slot_ceng10.c && ./generation_slot_ceng10
cc -O2 -std=c11 -Wall -Wextra -o bracket_quote_gate_data10 bracket_quote_gate_data10.c && ./bracket_quote_gate_data10
cc -O2 -std=c11 -Wall -Wextra -o refcount_guard_ceng01 refcount_guard_ceng01.c && ./refcount_guard_ceng01
cc -O2 -std=c11 -Wall -Wextra -o contact_surface_gate_data01 contact_surface_gate_data01.c && ./contact_surface_gate_data01
cc -O2 -std=c11 -Wall -Wextra -o hysteresis_guard_ceng02 hysteresis_guard_ceng02.c && ./hysteresis_guard_ceng02
cc -O2 -std=c11 -Wall -Wextra -o phone_contact_gate_data02 phone_contact_gate_data02.c && ./phone_contact_gate_data02
cc -O2 -std=c11 -Wall -Wextra -o dropped_plan_audit03 dropped_plan_audit03.c && ./dropped_plan_audit03
cc -O2 -std=c11 -Wall -Wextra -o circuit_breaker_ceng03 circuit_breaker_ceng03.c && ./circuit_breaker_ceng03
cc -O2 -std=c11 -Wall -Wextra -o coordinate_pair_gate_data03 coordinate_pair_gate_data03.c && ./coordinate_pair_gate_data03
cc -O2 -std=c11 -Wall -Wextra -o superseded_citation_audit04 superseded_citation_audit04.c && ./superseded_citation_audit04
cc -O2 -std=c11 -Wall -Wextra -o framed_digest_guard_ceng04 framed_digest_guard_ceng04.c && ./framed_digest_guard_ceng04
cc -O2 -std=c11 -Wall -Wextra -o credential_surface_gate_data04 credential_surface_gate_data04.c && ./credential_surface_gate_data04
cc -O2 -std=c11 -Wall -Wextra -o ci_verdict_honesty_audit05 ci_verdict_honesty_audit05.c && ./ci_verdict_honesty_audit05
cc -O2 -std=c11 -Wall -Wextra -o scope_widening_audit06 scope_widening_audit06.c && ./scope_widening_audit06
cc -O2 -std=c11 -Wall -Wextra -o curriculum_guard_data05 curriculum_guard_data05.c && ./curriculum_guard_data05
cc -O2 -std=c11 -Wall -Wextra -o lease_heartbeat_ceng05 lease_heartbeat_ceng05.c && ./lease_heartbeat_ceng05
cc -O2 -std=c11 -Wall -Wextra -o consecutive_dup_line_data06 consecutive_dup_line_data06.c && ./consecutive_dup_line_data06
cc -O2 -std=c11 -Wall -Wextra -o bounded_ring_ceng06 bounded_ring_ceng06.c && ./bounded_ring_ceng06
cc -O2 -std=c11 -Wall -Wextra -o bounded_stack_ceng07 bounded_stack_ceng07.c && ./bounded_stack_ceng07
cc -O2 -std=c11 -Wall -Wextra -o pair_length_ratio_data07 pair_length_ratio_data07.c && ./pair_length_ratio_data07
cc -O2 -std=c11 -Wall -Wextra -o numeral_value_parity_data08 numeral_value_parity_data08.c && ./numeral_value_parity_data08
cc -O2 -std=c11 -Wall -Wextra -o implication_direction_audit14 implication_direction_audit14.c && ./implication_direction_audit14
cc -O2 -std=c11 -Wall -Wextra -o union_find_ceng08 union_find_ceng08.c && ./union_find_ceng08
cc -O2 -std=c11 -Wall -Wextra -o bounded_heap_ceng09 bounded_heap_ceng09.c && ./bounded_heap_ceng09
cc -O2 -std=c11 -Wall -Wextra -o quantifier_strength_audit15 quantifier_strength_audit15.c && ./quantifier_strength_audit15
cc -O2 -std=c11 -Wall -Wextra -o negation_parity_gate_data09 negation_parity_gate_data09.c && ./negation_parity_gate_data09
cc -O2 -std=c11 -Wall -Wextra -o antitone_witness_theorem18 antitone_witness_theorem18.c && ./antitone_witness_theorem18
cc -O2 -std=c11 -Wall -Wextra -o bounded_arena_ceng10 bounded_arena_ceng10.c && ./bounded_arena_ceng10
cc -O2 -std=c11 -Wall -Wextra -o existence_construction_audit16 existence_construction_audit16.c && ./existence_construction_audit16
cc -O2 -std=c11 -Wall -Wextra -o sentence_count_parity_gate_data10 sentence_count_parity_gate_data10.c && ./sentence_count_parity_gate_data10
cc -O2 -std=c11 -Wall -Wextra -o monotone_periodic_witness_theorem20 monotone_periodic_witness_theorem20.c && ./monotone_periodic_witness_theorem20
cc -O2 -std=c11 -Wall -Wextra -o contraction_witness_theorem21 contraction_witness_theorem21.c && ./contraction_witness_theorem21
cc -O2 -std=c11 -Wall -Wextra -o comparative_claim_audit17 comparative_claim_audit17.c && ./comparative_claim_audit17
cc -O2 -std=c11 -Wall -Wextra -o unit_currency_parity_gate_data11 unit_currency_parity_gate_data11.c && ./unit_currency_parity_gate_data11
cc -O2 -std=c11 -Wall -Wextra -o bounded_bitset_ceng11 bounded_bitset_ceng11.c && ./bounded_bitset_ceng11
cc -O2 -std=c11 -Wall -Wextra -o additive_bounded_witness_theorem23 additive_bounded_witness_theorem23.c && ./additive_bounded_witness_theorem23
cc -O2 -std=c11 -Wall -Wextra -o foldl_witness_lean16 foldl_witness_lean16.c && ./foldl_witness_lean16
cc -O2 -std=c11 -Wall -Wextra -o nonexpansive_witness_theorem22 nonexpansive_witness_theorem22.c && ./nonexpansive_witness_theorem22
cc -O2 -std=c11 -Wall -Wextra -o causal_attribution_audit18 causal_attribution_audit18.c && ./causal_attribution_audit18
cc -O2 -std=c11 -Wall -Wextra -o placeholder_parity_gate_data12 placeholder_parity_gate_data12.c && ./placeholder_parity_gate_data12
cc -O2 -std=c11 -Wall -Wextra -o monotone_involution_witness_theorem24 monotone_involution_witness_theorem24.c && ./monotone_involution_witness_theorem24
cc -O2 -std=c11 -Wall -Wextra -o bounded_hashset_ceng12 bounded_hashset_ceng12.c && ./bounded_hashset_ceng12
cc -O2 -std=c11 -Wall -Wextra -o expansive_witness_theorem25 expansive_witness_theorem25.c && ./expansive_witness_theorem25
cc -O2 -std=c11 -Wall -Wextra -o zip_witness_lean17 zip_witness_lean17.c && ./zip_witness_lean17
cc -O2 -std=c11 -Wall -Wextra -o significance_wording_audit19 significance_wording_audit19.c && ./significance_wording_audit19
cc -O2 -std=c11 -Wall -Wextra -o bounded_sortedset_ceng13 bounded_sortedset_ceng13.c && ./bounded_sortedset_ceng13
cc -O2 -std=c11 -Wall -Wextra -o monotone_surjective_witness_theorem26 monotone_surjective_witness_theorem26.c && ./monotone_surjective_witness_theorem26
cc -O2 -std=c11 -Wall -Wextra -o concat_witness_lean18 concat_witness_lean18.c && ./concat_witness_lean18
cc -O2 -std=c11 -Wall -Wextra -o date_format_parity_gate_data13 date_format_parity_gate_data13.c && ./date_format_parity_gate_data13
cc -O2 -std=c11 -Wall -Wextra -o one_sided_bound_witness_theorem27 one_sided_bound_witness_theorem27.c && ./one_sided_bound_witness_theorem27
cc -O2 -std=c11 -Wall -Wextra -o bounded_deque_ceng14 bounded_deque_ceng14.c && ./bounded_deque_ceng14
cc -O2 -std=c11 -Wall -Wextra -o weekday_parity_gate_data14 weekday_parity_gate_data14.c && ./weekday_parity_gate_data14
cc -O2 -std=c11 -Wall -Wextra -o replicate_witness_lean19 replicate_witness_lean19.c && ./replicate_witness_lean19
cc -O2 -std=c11 -Wall -Wextra -o interval_touching_witness_theorem28 interval_touching_witness_theorem28.c && ./interval_touching_witness_theorem28
cc -O2 -std=c11 -Wall -Wextra -o successor_step_witness_theorem29 successor_step_witness_theorem29.c && ./successor_step_witness_theorem29
cc -O2 -std=c11 -Wall -Wextra -o percentage_wording_audit20 percentage_wording_audit20.c && ./percentage_wording_audit20
cc -O2 -std=c11 -Wall -Wextra -o range_witness_lean20 range_witness_lean20.c && ./range_witness_lean20
cc -O2 -std=c11 -Wall -Wextra -o bounded_lru_ceng15 bounded_lru_ceng15.c && ./bounded_lru_ceng15
cc -O2 -std=c11 -Wall -Wextra -o average_wording_audit21 average_wording_audit21.c && ./average_wording_audit21
cc -O2 -std=c11 -Wall -Wextra -o clock_time_parity_gate_data15 clock_time_parity_gate_data15.c && ./clock_time_parity_gate_data15
cc -O2 -std=c11 -Wall -Wextra -o exponential_cauchy_witness_theorem30 exponential_cauchy_witness_theorem30.c && ./exponential_cauchy_witness_theorem30
cc -O2 -std=c11 -Wall -Wextra -o doubling_step_witness_theorem31 doubling_step_witness_theorem31.c && ./doubling_step_witness_theorem31
cc -O2 -std=c11 -Wall -Wextra -o ordinal_parity_gate_data16 ordinal_parity_gate_data16.c && ./ordinal_parity_gate_data16
cc -O2 -std=c11 -Wall -Wextra -o sum_witness_lean21 sum_witness_lean21.c && ./sum_witness_lean21
cc -O2 -std=c11 -Wall -Wextra -o rank_wording_audit22 rank_wording_audit22.c && ./rank_wording_audit22
cc -O2 -std=c11 -Wall -Wextra -o bounded_ttl_ceng16 bounded_ttl_ceng16.c && ./bounded_ttl_ceng16
cc -O2 -std=c11 -Wall -Wextra -o capped_addition_cancellation_witness_theorem33 capped_addition_cancellation_witness_theorem33.c && ./capped_addition_cancellation_witness_theorem33
cc -O2 -std=c11 -Wall -Wextra -o max_min_monotone_witness_theorem32 max_min_monotone_witness_theorem32.c && ./max_min_monotone_witness_theorem32
cc -O2 -std=c11 -Wall -Wextra -o distance_witness_theorem35 distance_witness_theorem35.c && ./distance_witness_theorem35
cc -O2 -std=c11 -Wall -Wextra -o zero_failure_wording_audit23 zero_failure_wording_audit23.c && ./zero_failure_wording_audit23
cc -O2 -std=c11 -Wall -Wextra -o fraction_parity_gate_data17 fraction_parity_gate_data17.c && ./fraction_parity_gate_data17
cc -O2 -std=c11 -Wall -Wextra -o bounded_builder_ceng17 bounded_builder_ceng17.c && ./bounded_builder_ceng17
cc -O2 -std=c11 -Wall -Wextra -o median_three_witness_theorem34 median_three_witness_theorem34.c && ./median_three_witness_theorem34
cc -O2 -std=c11 -Wall -Wextra -o halving_witness_theorem36 halving_witness_theorem36.c && ./halving_witness_theorem36
cc -O2 -std=c11 -Wall -Wextra -o temperature_parity_gate_data18 temperature_parity_gate_data18.c && ./temperature_parity_gate_data18
cc -O2 -std=c11 -Wall -Wextra -o extremal_wording_audit24 extremal_wording_audit24.c && ./extremal_wording_audit24
cc -O2 -std=c11 -Wall -Wextra -o bounded_varint_ceng18 bounded_varint_ceng18.c && ./bounded_varint_ceng18
cc -O2 -std=c11 -Wall -Wextra -o crc32_ceng19 crc32_ceng19.c && ./crc32_ceng19
cc -O2 -std=c11 -Wall -Wextra -o find_witness_lean24 find_witness_lean24.c && ./find_witness_lean24
cc -O2 -std=c11 -Wall -Wextra -o majority_wording_audit25 majority_wording_audit25.c && ./majority_wording_audit25
cc -O2 -std=c11 -Wall -Wextra -o duration_parity_gate_data19 duration_parity_gate_data19.c && ./duration_parity_gate_data19
cc -O2 -std=c11 -Wall -Wextra -o trend_wording_audit26 trend_wording_audit26.c && ./trend_wording_audit26
cc -O2 -std=c11 -Wall -Wextra -o base64_strict_ceng20 base64_strict_ceng20.c && ./base64_strict_ceng20
cc -O2 -std=c11 -Wall -Wextra -o mass_parity_gate_data20 mass_parity_gate_data20.c && ./mass_parity_gate_data20
cc -O2 -std=c11 -Wall -Wextra -o hex_strict_ceng21 hex_strict_ceng21.c && ./hex_strict_ceng21
cc -O2 -std=c11 -Wall -Wextra -o length_parity_gate_data21 length_parity_gate_data21.c && ./length_parity_gate_data21
cc -O2 -std=c11 -Wall -Wextra -o forecast_wording_audit27 forecast_wording_audit27.c && ./forecast_wording_audit27
cc -O2 -std=c11 -Wall -Wextra -o decimal_strict_ceng22 decimal_strict_ceng22.c && ./decimal_strict_ceng22
cc -O2 -std=c11 -Wall -Wextra -o area_parity_gate_data22 area_parity_gate_data22.c && ./area_parity_gate_data22
cc -O2 -std=c11 -Wall -Wextra -o conditional_forecast_wording_audit28 conditional_forecast_wording_audit28.c && ./conditional_forecast_wording_audit28
cc -O2 -std=c11 -Wall -Wextra -o volume_parity_gate_data23 volume_parity_gate_data23.c && ./volume_parity_gate_data23
cc -O2 -std=c11 -Wall -Wextra -o sample_wording_audit29 sample_wording_audit29.c && ./sample_wording_audit29
cc -O2 -std=c11 -Wall -Wextra -o ipv4_strict_ceng23 ipv4_strict_ceng23.c && ./ipv4_strict_ceng23
cc -O2 -std=c11 -Wall -Wextra -o speed_parity_gate_data24 speed_parity_gate_data24.c && ./speed_parity_gate_data24
cc -O2 -std=c11 -Wall -Wextra -o mac48_strict_ceng24 mac48_strict_ceng24.c && ./mac48_strict_ceng24
cc -O2 -std=c11 -Wall -Wextra -o maturity_wording_audit30 maturity_wording_audit30.c && ./maturity_wording_audit30
cc -O2 -std=c11 -Wall -Wextra -o energy_parity_gate_data25 energy_parity_gate_data25.c && ./energy_parity_gate_data25
cc -O2 -std=c11 -Wall -Wextra -o anonymity_wording_audit31 anonymity_wording_audit31.c && ./anonymity_wording_audit31
cc -O2 -std=c11 -Wall -Wextra -o uuid_strict_ceng25 uuid_strict_ceng25.c && ./uuid_strict_ceng25
cc -O2 -std=c11 -Wall -Wextra -o power_parity_gate_data26 power_parity_gate_data26.c && ./power_parity_gate_data26
cc -O2 -std=c11 -Wall -Wextra -o deterministic_wording_audit32 deterministic_wording_audit32.c && ./deterministic_wording_audit32
cc -O2 -std=c11 -Wall -Wextra -o semver_strict_ceng26 semver_strict_ceng26.c && ./semver_strict_ceng26
cc -O2 -std=c11 -Wall -Wextra -o corpus_line_length_distribution_gate_data27 corpus_line_length_distribution_gate_data27.c && ./corpus_line_length_distribution_gate_data27
cc -O2 -std=c11 -Wall -Wextra -o endian_stable_ceng27 endian_stable_ceng27.c && ./endian_stable_ceng27
cc -O2 -std=c11 -Wall -Wextra -o evidence_tier_wording_audit33 evidence_tier_wording_audit33.c && ./evidence_tier_wording_audit33
cc -O2 -std=c11 -Wall -Wextra -o frequency_parity_gate_data28 frequency_parity_gate_data28.c && ./frequency_parity_gate_data28
cc -O2 -std=c11 -Wall -Wextra -o clock_hms_strict_ceng28 clock_hms_strict_ceng28.c && ./clock_hms_strict_ceng28
cc -O2 -std=c11 -Wall -Wextra -o uniqueness_wording_audit34 uniqueness_wording_audit34.c && ./uniqueness_wording_audit34
cc -O2 -std=c11 -Wall -Wextra -o roman_numeral_strict_ceng29 roman_numeral_strict_ceng29.c && ./roman_numeral_strict_ceng29
cc -O2 -std=c11 -Wall -Wextra -o pressure_parity_gate_data29 pressure_parity_gate_data29.c && ./pressure_parity_gate_data29
cc -O2 -std=c11 -Wall -Wextra -o calibration_wording_audit35 calibration_wording_audit35.c && ./calibration_wording_audit35
cc -O2 -std=c11 -Wall -Wextra -o isbn13_strict_ceng30 isbn13_strict_ceng30.c && ./isbn13_strict_ceng30
cc -O2 -std=c11 -Wall -Wextra -o metric_wording_audit36 metric_wording_audit36.c && ./metric_wording_audit36
cc -O2 -std=c11 -Wall -Wextra -o tsv_field_count_strict_data30 tsv_field_count_strict_data30.c && ./tsv_field_count_strict_data30
cc -O2 -std=c11 -Wall -Wextra -o luhn_strict_ceng31 luhn_strict_ceng31.c && ./luhn_strict_ceng31
cc -O2 -std=c11 -Wall -Wextra -o iban_mod97_strict_ceng32 iban_mod97_strict_ceng32.c && ./iban_mod97_strict_ceng32
cc -O2 -std=c11 -Wall -Wextra -o speedup_wording_audit37 speedup_wording_audit37.c && ./speedup_wording_audit37
cc -O2 -std=c11 -Wall -Wextra -o csv_quoting_strict_data31 csv_quoting_strict_data31.c && ./csv_quoting_strict_data31
cc -O2 -std=c11 -Wall -Wextra -o latency_wording_audit38 latency_wording_audit38.c && ./latency_wording_audit38
cc -O2 -std=c11 -Wall -Wextra -o benchmark_wording_audit39 benchmark_wording_audit39.c && ./benchmark_wording_audit39
cc -O2 -std=c11 -Wall -Wextra -o issn_strict_ceng33 issn_strict_ceng33.c && ./issn_strict_ceng33
cc -O2 -std=c11 -Wall -Wextra -o json_lines_strict_data32 json_lines_strict_data32.c && ./json_lines_strict_data32
cc -O2 -std=c11 -Wall -Wextra -o hype_wording_audit40 hype_wording_audit40.c && ./hype_wording_audit40
cc -O2 -std=c11 -Wall -Wextra -o ini_strict_data33 ini_strict_data33.c && ./ini_strict_data33
cc -O2 -std=c11 -Wall -Wextra -o vin_strict_ceng34 vin_strict_ceng34.c && ./vin_strict_ceng34
cc -O2 -std=c11 -Wall -Wextra -o intelligence_wording_audit41 intelligence_wording_audit41.c && ./intelligence_wording_audit41
cc -O2 -std=c11 -Wall -Wextra -o toml_strict_data34 toml_strict_data34.c && ./toml_strict_data34
cc -O2 -std=c11 -Wall -Wextra -o ean13_strict_ceng35 ean13_strict_ceng35.c && ./ean13_strict_ceng35
cc -O2 -std=c11 -Wall -Wextra -o certainty_wording_audit42 certainty_wording_audit42.c && ./certainty_wording_audit42
cc -O2 -std=c11 -Wall -Wextra -o dotenv_strict_data35 dotenv_strict_data35.c && ./dotenv_strict_data35
cc -O2 -std=c11 -Wall -Wextra -o realtime_wording_audit43 realtime_wording_audit43.c && ./realtime_wording_audit43
cc -O2 -std=c11 -Wall -Wextra -o isbn10_strict_ceng36 isbn10_strict_ceng36.c && ./isbn10_strict_ceng36
cc -O2 -std=c11 -Wall -Wextra -o gitconfig_strict_data36 gitconfig_strict_data36.c && ./gitconfig_strict_data36
cc -O2 -std=c11 -Wall -Wextra -o isin_strict_ceng37 isin_strict_ceng37.c && ./isin_strict_ceng37
cc -O2 -std=c11 -Wall -Wextra -o scalability_wording_audit44 scalability_wording_audit44.c && ./scalability_wording_audit44
cc -O2 -std=c11 -Wall -Wextra -o reliability_wording_audit45 reliability_wording_audit45.c && ./reliability_wording_audit45
cc -O2 -std=c11 -Wall -Wextra -o lei_strict_ceng38 lei_strict_ceng38.c && ./lei_strict_ceng38
cc -O2 -std=c11 -Wall -Wextra -o editorconfig_strict_data37 editorconfig_strict_data37.c && ./editorconfig_strict_data37
cc -O2 -std=c11 -Wall -Wextra -o portability_wording_audit46 portability_wording_audit46.c && ./portability_wording_audit46
cc -O2 -std=c11 -Wall -Wextra -o orcid_strict_ceng39 orcid_strict_ceng39.c && ./orcid_strict_ceng39
cc -O2 -std=c11 -Wall -Wextra -o gitattributes_strict_data38 gitattributes_strict_data38.c && ./gitattributes_strict_data38
cc -O2 -std=c11 -Wall -Wextra -o npmrc_strict_data39 npmrc_strict_data39.c && ./npmrc_strict_data39
cc -O2 -std=c11 -Wall -Wextra -o cas_rn_strict_ceng40 cas_rn_strict_ceng40.c && ./cas_rn_strict_ceng40
cc -O2 -std=c11 -Wall -Wextra -o security_wording_audit47 security_wording_audit47.c && ./security_wording_audit47
cc -O2 -std=c11 -Wall -Wextra -o accuracy_wording_audit48 accuracy_wording_audit48.c && ./accuracy_wording_audit48
cc -O2 -std=c11 -Wall -Wextra -o cusip_strict_ceng41 cusip_strict_ceng41.c && ./cusip_strict_ceng41
cc -O2 -std=c11 -Wall -Wextra -o dockerignore_strict_data40 dockerignore_strict_data40.c && ./dockerignore_strict_data40
cc -O2 -std=c11 -Wall -Wextra -o robustness_wording_audit49 robustness_wording_audit49.c && ./robustness_wording_audit49
cc -O2 -std=c11 -Wall -Wextra -o gitignore_strict_data41 gitignore_strict_data41.c && ./gitignore_strict_data41
cc -O2 -std=c11 -Wall -Wextra -o sedol_strict_ceng42 sedol_strict_ceng42.c && ./sedol_strict_ceng42
cc -O2 -std=c11 -Wall -Wextra -o efficiency_wording_audit50 efficiency_wording_audit50.c && ./efficiency_wording_audit50
cc -O2 -std=c11 -Wall -Wextra -o s10_upu_strict_ceng43 s10_upu_strict_ceng43.c && ./s10_upu_strict_ceng43
cc -O2 -std=c11 -Wall -Wextra -o properties_strict_data42 properties_strict_data42.c && ./properties_strict_data42
cc -O2 -std=c11 -Wall -Wextra -o flawless_wording_audit51 flawless_wording_audit51.c && ./flawless_wording_audit51
cc -O2 -std=c11 -Wall -Wextra -o isrc_strict_ceng44 isrc_strict_ceng44.c && ./isrc_strict_ceng44
cc -O2 -std=c11 -Wall -Wextra -o iswc_strict_ceng45 iswc_strict_ceng45.c && ./iswc_strict_ceng45
cc -O2 -std=c11 -Wall -Wextra -o mailmap_strict_data43 mailmap_strict_data43.c && ./mailmap_strict_data43
cc -O2 -std=c11 -Wall -Wextra -o seamless_wording_audit52 seamless_wording_audit52.c && ./seamless_wording_audit52
cc -O2 -std=c11 -Wall -Wextra -o gitmodules_strict_data44 gitmodules_strict_data44.c && ./gitmodules_strict_data44
cc -O2 -std=c11 -Wall -Wextra -o effortless_wording_audit53 effortless_wording_audit53.c && ./effortless_wording_audit53
cc -O2 -std=c11 -Wall -Wextra -o codeowners_strict_data45 codeowners_strict_data45.c && ./codeowners_strict_data45
cc -O2 -std=c11 -Wall -Wextra -o ismn_strict_ceng46 ismn_strict_ceng46.c && ./ismn_strict_ceng46
cc -O2 -std=c11 -Wall -Wextra -o foolproof_wording_audit54 foolproof_wording_audit54.c && ./foolproof_wording_audit54
cc -O2 -std=c11 -Wall -Wextra -o sscc_strict_ceng47 sscc_strict_ceng47.c && ./sscc_strict_ceng47
cc -O2 -std=c11 -Wall -Wextra -o robots_strict_data46 robots_strict_data46.c && ./robots_strict_data46
cc -O2 -std=c11 -Wall -Wextra -o isni_strict_ceng48 isni_strict_ceng48.c && ./isni_strict_ceng48
cc -O2 -std=c11 -Wall -Wextra -o delightful_wording_audit55 delightful_wording_audit55.c && ./delightful_wording_audit55
cc -O2 -std=c11 -Wall -Wextra -o funding_strict_data47 funding_strict_data47.c && ./funding_strict_data47
cc -O2 -std=c11 -Wall -Wextra -o magical_wording_audit56 magical_wording_audit56.c && ./magical_wording_audit56
cc -O2 -std=c11 -Wall -Wextra -o gtin14_strict_ceng49 gtin14_strict_ceng49.c && ./gtin14_strict_ceng49
cc -O2 -std=c11 -Wall -Wextra -o citation_cff_strict_data48 citation_cff_strict_data48.c && ./citation_cff_strict_data48
cc -O2 -std=c11 -Wall -Wextra -o bulletproof_wording_audit57 bulletproof_wording_audit57.c && ./bulletproof_wording_audit57
cc -O2 -std=c11 -Wall -Wextra -o futureproof_wording_audit58 futureproof_wording_audit58.c && ./futureproof_wording_audit58
cc -O2 -std=c11 -Wall -Wextra -o gtin8_strict_ceng50 gtin8_strict_ceng50.c && ./gtin8_strict_ceng50
cc -O2 -std=c11 -Wall -Wextra -o security_txt_strict_data49 security_txt_strict_data49.c && ./security_txt_strict_data49
cc -O2 -std=c11 -Wall -Wextra -o ads_txt_strict_data50 ads_txt_strict_data50.c && ./ads_txt_strict_data50
cc -O2 -std=c11 -Wall -Wextra -o gln_strict_ceng51 gln_strict_ceng51.c && ./gln_strict_ceng51
cc -O2 -std=c11 -Wall -Wextra -o humans_txt_strict_data51 humans_txt_strict_data51.c && ./humans_txt_strict_data51
cc -O2 -std=c11 -Wall -Wextra -o production_ready_wording_audit59 production_ready_wording_audit59.c && ./production_ready_wording_audit59
cc -O2 -std=c11 -Wall -Wextra -o grai_strict_ceng52 grai_strict_ceng52.c && ./grai_strict_ceng52
cc -O2 -std=c11 -Wall -Wextra -o llms_txt_strict_data52 llms_txt_strict_data52.c && ./llms_txt_strict_data52
cc -O2 -std=c11 -Wall -Wextra -o enterprise_ready_wording_audit60 enterprise_ready_wording_audit60.c && ./enterprise_ready_wording_audit60
cc -O2 -std=c11 -Wall -Wextra -o gdti_strict_ceng53 gdti_strict_ceng53.c && ./gdti_strict_ceng53
cc -O2 -std=c11 -Wall -Wextra -o gsrn_strict_ceng54 gsrn_strict_ceng54.c && ./gsrn_strict_ceng54
cc -O2 -std=c11 -Wall -Wextra -o turnkey_wording_audit61 turnkey_wording_audit61.c && ./turnkey_wording_audit61
cc -O2 -std=c11 -Wall -Wextra -o sitemap_xml_strict_data53 sitemap_xml_strict_data53.c && ./sitemap_xml_strict_data53
cc -O2 -std=c11 -Wall -Wextra -o gsin_strict_ceng55 gsin_strict_ceng55.c && ./gsin_strict_ceng55
cc -O2 -std=c11 -Wall -Wextra -o browserconfig_xml_strict_data54 browserconfig_xml_strict_data54.c && ./browserconfig_xml_strict_data54
cc -O2 -std=c11 -Wall -Wextra -o unprecedented_wording_audit62 unprecedented_wording_audit62.c && ./unprecedented_wording_audit62
cc -O2 -std=c11 -Wall -Wextra -o gtin12_strict_ceng56 gtin12_strict_ceng56.c && ./gtin12_strict_ceng56
cc -O2 -std=c11 -Wall -Wextra -o unmatched_wording_audit63 unmatched_wording_audit63.c && ./unmatched_wording_audit63
cc -O2 -std=c11 -Wall -Wextra -o manifest_webmanifest_strict_data55 manifest_webmanifest_strict_data55.c && ./manifest_webmanifest_strict_data55
cc -O2 -std=c11 -Wall -Wextra -o assetlinks_json_strict_data56 assetlinks_json_strict_data56.c && ./assetlinks_json_strict_data56
cc -O2 -std=c11 -Wall -Wextra -o world_class_wording_audit64 world_class_wording_audit64.c && ./world_class_wording_audit64
cc -O2 -std=c11 -Wall -Wextra -o aba_rtn_strict_ceng57 aba_rtn_strict_ceng57.c && ./aba_rtn_strict_ceng57
cc -O2 -std=c11 -Wall -Wextra -o award_winning_wording_audit65 award_winning_wording_audit65.c && ./award_winning_wording_audit65
cc -O2 -std=c11 -Wall -Wextra -o nhs_number_strict_ceng58 nhs_number_strict_ceng58.c && ./nhs_number_strict_ceng58
cc -O2 -std=c11 -Wall -Wextra -o opensearch_xml_strict_data57 opensearch_xml_strict_data57.c && ./opensearch_xml_strict_data57
cc -O2 -std=c11 -Wall -Wextra -o mta_sts_txt_strict_data58 mta_sts_txt_strict_data58.c && ./mta_sts_txt_strict_data58
cc -O2 -std=c11 -Wall -Wextra -o best_selling_wording_audit66 best_selling_wording_audit66.c && ./best_selling_wording_audit66
cc -O2 -std=c11 -Wall -Wextra -o figi_strict_ceng59 figi_strict_ceng59.c && ./figi_strict_ceng59
cc -O2 -std=c11 -Wall -Wextra -o industry_leading_wording_audit67 industry_leading_wording_audit67.c && ./industry_leading_wording_audit67
cc -O2 -std=c11 -Wall -Wextra -o gpc_json_strict_data59 gpc_json_strict_data59.c && ./gpc_json_strict_data59
cc -O2 -std=c11 -Wall -Wextra -o imo_number_strict_ceng60 imo_number_strict_ceng60.c && ./imo_number_strict_ceng60
cc -O2 -std=c11 -Wall -Wextra -o best_in_class_wording_audit68 best_in_class_wording_audit68.c && ./best_in_class_wording_audit68
cc -O2 -std=c11 -Wall -Wextra -o atproto_did_strict_data60 atproto_did_strict_data60.c && ./atproto_did_strict_data60
cc -O2 -std=c11 -Wall -Wextra -o npi_strict_ceng61 npi_strict_ceng61.c && ./npi_strict_ceng61
cc -O2 -std=c11 -Wall -Wextra -o dea_number_strict_ceng62 dea_number_strict_ceng62.c && ./dea_number_strict_ceng62
cc -O2 -std=c11 -Wall -Wextra -o top_rated_wording_audit69 top_rated_wording_audit69.c && ./top_rated_wording_audit69
cc -O2 -std=c11 -Wall -Wextra -o nostr_json_strict_data61 nostr_json_strict_data61.c && ./nostr_json_strict_data61
cc -O2 -std=c11 -Wall -Wextra -o critically_acclaimed_wording_audit70 critically_acclaimed_wording_audit70.c && ./critically_acclaimed_wording_audit70
cc -O2 -std=c11 -Wall -Wextra -o fan_favorite_wording_audit80 fan_favorite_wording_audit80.c && ./fan_favorite_wording_audit80
cc -O2 -std=c11 -Wall -Wextra -o chart_topping_wording_audit81 chart_topping_wording_audit81.c && ./chart_topping_wording_audit81
cc -O2 -std=c11 -Wall -Wextra -o record_breaking_wording_audit83 record_breaking_wording_audit83.c && ./record_breaking_wording_audit83
cc -O2 -std=c11 -Wall -Wextra -o groundbreaking_wording_audit88 groundbreaking_wording_audit88.c && ./groundbreaking_wording_audit88
cc -O2 -std=c11 -Wall -Wextra -o next_generation_wording_audit109 next_generation_wording_audit109.c && ./next_generation_wording_audit109
cc -O2 -std=c11 -Wall -Wextra -o gold_standard_wording_audit111 gold_standard_wording_audit111.c && ./gold_standard_wording_audit111
cc -O2 -std=c11 -Wall -Wextra -o best_of_breed_wording_audit114 best_of_breed_wording_audit114.c && ./best_of_breed_wording_audit114
cc -O2 -std=c11 -Wall -Wextra -o first_of_its_kind_wording_audit116 first_of_its_kind_wording_audit116.c && ./first_of_its_kind_wording_audit116
cc -O2 -std=c11 -Wall -Wextra -o research_era_wording_audit122 research_era_wording_audit122.c && ./research_era_wording_audit122
cc -O2 -std=c11 -Wall -Wextra -o disruptive_wording_audit125 disruptive_wording_audit125.c && ./disruptive_wording_audit125
