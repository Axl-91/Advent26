let extract_bracket_contents text =
  let rec find_next start_index results =
    try
      let opening_bracket = String.index_from text start_index '[' in
      let closing_bracket =
        String.index_from text (opening_bracket + 1) ']'
      in
      let content =
        String.sub text (opening_bracket + 1)
          (closing_bracket - opening_bracket - 1)
      in
      find_next (closing_bracket + 1) (content :: results)
    with Not_found ->
      Array.of_list (List.rev results)
  in
  find_next 0 []

let () =
  let input =
    In_channel.with_open_text "input_test" In_channel.input_all
  in
  let buttons = extract_bracket_contents input in
  Array.iter print_endline buttons
