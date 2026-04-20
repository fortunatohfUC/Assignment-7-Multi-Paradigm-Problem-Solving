(* stats.ml - Basic Statistics Calculator (Functional Approach)
 *
 * Calculates mean, median, and mode for a list of integers.
 * Demonstrates functional programming in OCaml using immutable data,
 * higher-order functions (fold, map, filter), and pattern matching.
 *)

(* ------------------------------------------------------------------ *)
(*  Mean – uses List.fold_left to sum, then divides by length          *)
(* ------------------------------------------------------------------ *)
let calculate_mean lst =
  let sum = List.fold_left (fun acc x -> acc + x) 0 lst in
  float_of_int sum /. float_of_int (List.length lst)

(* ------------------------------------------------------------------ *)
(*  Median – sorts the list and picks the middle element(s)            *)
(* ------------------------------------------------------------------ *)
let calculate_median lst =
  let sorted = List.sort compare lst in
  let n = List.length sorted in
  if n mod 2 = 1 then
    float_of_int (List.nth sorted (n / 2))
  else
    let mid1 = List.nth sorted (n / 2 - 1) in
    let mid2 = List.nth sorted (n / 2) in
    float_of_int (mid1 + mid2) /. 2.0

(* ------------------------------------------------------------------ *)
(*  Mode – builds a frequency map with fold, then filters for max      *)
(* ------------------------------------------------------------------ *)
let calculate_mode lst =
  (* Build frequency map: list of (value, count) pairs *)
  let freq_map =
    List.fold_left
      (fun acc x ->
        if List.mem_assoc x acc then
          List.map (fun (k, v) -> if k = x then (k, v + 1) else (k, v)) acc
        else
          (x, 1) :: acc)
      [] lst
  in
  (* Find the maximum frequency *)
  let max_freq =
    List.fold_left (fun acc (_, v) -> max acc v) 0 freq_map
  in
  (* Filter to keep only values with the maximum frequency *)
  let modes =
    List.filter (fun (_, v) -> v = max_freq) freq_map
    |> List.map fst
    |> List.sort compare
  in
  (modes, max_freq)

(* ------------------------------------------------------------------ *)
(*  Display helpers                                                    *)
(* ------------------------------------------------------------------ *)
let string_of_int_list lst =
  "[" ^ (String.concat ", " (List.map string_of_int lst)) ^ "]"

let print_stats label lst =
  Printf.printf "Dataset: %s\n\n" (string_of_int_list lst);
  Printf.printf "Mean:    %.2f\n" (calculate_mean lst);
  Printf.printf "Median:  %.2f\n" (calculate_median lst);
  let (modes, freq) = calculate_mode lst in
  Printf.printf "Mode:    %s (frequency: %d)\n"
    (String.concat ", " (List.map string_of_int modes)) freq

(* ------------------------------------------------------------------ *)
(*  Main entry point                                                   *)
(* ------------------------------------------------------------------ *)
let () =
  Printf.printf "===========================================\n";
  Printf.printf "   Statistics Calculator (OCaml - Functional)\n";
  Printf.printf "===========================================\n\n";

  let dataset1 = [4; 7; 2; 7; 1; 3; 4; 7; 5; 4] in
  print_stats "Primary" dataset1;

  Printf.printf "\n--- Additional test with even-length dataset ---\n\n";

  let dataset2 = [10; 20; 30; 40; 50; 60] in
  print_stats "Secondary" dataset2
