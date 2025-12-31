let is_op c =
  c="*" || c="-" || c= "+" || c="/" || c="^" || c="!"
;;
let facto a =
  (* cacul d'une factoriel *)
  let b= int_of_float a in
  let rec aux a=
    if a = 0 then 1
    else a*aux (a-1)
  in
  float_of_int (aux b)
;;

let cal op a b = (*fonction permettant de réaliser les operation ayant deux operants *)
  let a1=float_of_string a in
  let b1=float_of_string b in
  if op="+" then
    b1+.a1 
  else if op="-" then
    b1-.a1 
  else if op="*" then
    b1 *. a1 
  else if op="^" then
    b1 ** a1 
  (*else if op="!" then
    ( facto a1 ) , b1*)
  else b1 /. a1 
;;
let eval expr = (*fonction permettant d'évaluer une expression en notation polainaise et de renvoyer son résultat*)
  let l =String.split_on_char '_' expr in (* O(|expr|) *)
  let p = Stack.create() in
  let len= List.length l in
  for i=0 to len-1 do
    (* tout les élément de jusqu'au i-1 ème ont été traités *)
    let elt = List.nth l i in
    if elt= "" then (* sécurité permettant d'échaper les espaces malgré la séparation avec split_on_char*)
      ()
    else if elt="!" then 
      begin
        let a = Stack.pop p in
        let b= float_of_string a in
        let vale1= string_of_float ( facto b) in
        Stack.push vale1 p
      end
    else if is_op elt then
      begin
        let a= Stack.pop p in
        let b= Stack.pop p in
        let vale1 =string_of_float (cal elt a b ) in
        Stack.push vale1 p
      end
    else
      Stack.push elt p
  done;
  Stack.pop p
;;
let listen () = (* fonction permettant de récuperer l'entrée standard *)
  try
    let expr =read_line() in
    let result = eval expr in
    print_string(result);
    print_newline();
  with
    End_of_file -> ()
;;

let () =listen ()
;;
