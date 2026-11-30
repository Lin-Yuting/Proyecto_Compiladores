// A Bison parser, made by GNU Bison 3.8.2.

// Skeleton implementation for Bison LALR(1) parsers in C++

// Copyright (C) 2002-2015, 2018-2021 Free Software Foundation, Inc.

// This program is free software: you can redistribute it and/or modify
// it under the terms of the GNU General Public License as published by
// the Free Software Foundation, either version 3 of the License, or
// (at your option) any later version.

// This program is distributed in the hope that it will be useful,
// but WITHOUT ANY WARRANTY; without even the implied warranty of
// MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
// GNU General Public License for more details.

// You should have received a copy of the GNU General Public License
// along with this program.  If not, see <https://www.gnu.org/licenses/>.

// As a special exception, you may create a larger work that contains
// part or all of the Bison parser skeleton and distribute that work
// under terms of your choice, so long as that work isn't itself a
// parser generator using the skeleton or a modified version thereof
// as a parser skeleton.  Alternatively, if you modify or redistribute
// the parser skeleton itself, you may (at your option) remove this
// special exception, which will cause the skeleton and the resulting
// Bison output files to be licensed under the GNU General Public
// License without this special exception.

// This special exception was added by the Free Software Foundation in
// version 2.2 of Bison.

// DO NOT RELY ON FEATURES THAT ARE NOT DOCUMENTED in the manual,
// especially those whose name start with YY_ or yy_.  They are
// private implementation details that can be changed or removed.

// "%code top" blocks.
#line 28 "parser.y"

  /* El código que genera Bison declara yynerrs_ y no lo usa;
     clang (macOS) lo marca como advertencia. Se silencia solo aquí. */
  #pragma GCC diagnostic ignored "-Wunused-but-set-variable"

#line 45 "parser.cpp"




#include "parser.hpp"


// Unqualified %code blocks.
#line 55 "parser.y"

  #include <iostream>

  /* Posición de un símbolo (@n) para los mensajes de error semántico. */
  static semantica::Pos pos(const yy::location& l)
  {
    return { l.begin.line, l.begin.column };
  }

  /* Corre un punto neurálgico. Si lanza ErrorSemantico, lo convierte en un
     error de Bison con línea y columna, igual que los errores léxicos:
     se imprime con yy::parser::error y parse() regresa 1. */
  #define NP(llamada)                                                        \
    try { llamada; }                                                         \
    catch (const semantica::ErrorSemantico& e) {                             \
      yy::location l;                                                        \
      l.begin.line = l.end.line = e.pos.linea;                               \
      l.begin.column = l.end.column = e.pos.columna;                         \
      throw syntax_error(l, std::string("error semántico: ") + e.what());    \
    }

#line 76 "parser.cpp"


#ifndef YY_
# if defined YYENABLE_NLS && YYENABLE_NLS
#  if ENABLE_NLS
#   include <libintl.h> // FIXME: INFRINGES ON USER NAME SPACE.
#   define YY_(msgid) dgettext ("bison-runtime", msgid)
#  endif
# endif
# ifndef YY_
#  define YY_(msgid) msgid
# endif
#endif


// Whether we are compiled with exception support.
#ifndef YY_EXCEPTIONS
# if defined __GNUC__ && !defined __EXCEPTIONS
#  define YY_EXCEPTIONS 0
# else
#  define YY_EXCEPTIONS 1
# endif
#endif

#define YYRHSLOC(Rhs, K) ((Rhs)[K].location)
/* YYLLOC_DEFAULT -- Set CURRENT to span from RHS[1] to RHS[N].
   If N is 0, then set CURRENT to the empty location which ends
   the previous symbol: RHS[0] (always defined).  */

# ifndef YYLLOC_DEFAULT
#  define YYLLOC_DEFAULT(Current, Rhs, N)                               \
    do                                                                  \
      if (N)                                                            \
        {                                                               \
          (Current).begin  = YYRHSLOC (Rhs, 1).begin;                   \
          (Current).end    = YYRHSLOC (Rhs, N).end;                     \
        }                                                               \
      else                                                              \
        {                                                               \
          (Current).begin = (Current).end = YYRHSLOC (Rhs, 0).end;      \
        }                                                               \
    while (false)
# endif


// Enable debugging if requested.
#if YYDEBUG

// A pseudo ostream that takes yydebug_ into account.
# define YYCDEBUG if (yydebug_) (*yycdebug_)

# define YY_SYMBOL_PRINT(Title, Symbol)         \
  do {                                          \
    if (yydebug_)                               \
    {                                           \
      *yycdebug_ << Title << ' ';               \
      yy_print_ (*yycdebug_, Symbol);           \
      *yycdebug_ << '\n';                       \
    }                                           \
  } while (false)

# define YY_REDUCE_PRINT(Rule)          \
  do {                                  \
    if (yydebug_)                       \
      yy_reduce_print_ (Rule);          \
  } while (false)

# define YY_STACK_PRINT()               \
  do {                                  \
    if (yydebug_)                       \
      yy_stack_print_ ();                \
  } while (false)

#else // !YYDEBUG

# define YYCDEBUG if (false) std::cerr
# define YY_SYMBOL_PRINT(Title, Symbol)  YY_USE (Symbol)
# define YY_REDUCE_PRINT(Rule)           static_cast<void> (0)
# define YY_STACK_PRINT()                static_cast<void> (0)

#endif // !YYDEBUG

#define yyerrok         (yyerrstatus_ = 0)
#define yyclearin       (yyla.clear ())

#define YYACCEPT        goto yyacceptlab
#define YYABORT         goto yyabortlab
#define YYERROR         goto yyerrorlab
#define YYRECOVERING()  (!!yyerrstatus_)

namespace yy {
#line 168 "parser.cpp"

  /// Build a parser object.
  parser::parser (semantica::Contexto& sem_yyarg, semantica::GeneradorCuadruplos& gen_yyarg)
#if YYDEBUG
    : yydebug_ (false),
      yycdebug_ (&std::cerr),
#else
    :
#endif
      sem (sem_yyarg),
      gen (gen_yyarg)
  {}

  parser::~parser ()
  {}

  parser::syntax_error::~syntax_error () YY_NOEXCEPT YY_NOTHROW
  {}

  /*---------.
  | symbol.  |
  `---------*/



  // by_state.
  parser::by_state::by_state () YY_NOEXCEPT
    : state (empty_state)
  {}

  parser::by_state::by_state (const by_state& that) YY_NOEXCEPT
    : state (that.state)
  {}

  void
  parser::by_state::clear () YY_NOEXCEPT
  {
    state = empty_state;
  }

  void
  parser::by_state::move (by_state& that)
  {
    state = that.state;
    that.clear ();
  }

  parser::by_state::by_state (state_type s) YY_NOEXCEPT
    : state (s)
  {}

  parser::symbol_kind_type
  parser::by_state::kind () const YY_NOEXCEPT
  {
    if (state == empty_state)
      return symbol_kind::S_YYEMPTY;
    else
      return YY_CAST (symbol_kind_type, yystos_[+state]);
  }

  parser::stack_symbol_type::stack_symbol_type ()
  {}

  parser::stack_symbol_type::stack_symbol_type (YY_RVREF (stack_symbol_type) that)
    : super_type (YY_MOVE (that.state), YY_MOVE (that.location))
  {
    switch (that.kind ())
    {
      case symbol_kind::S_id_factor: // id_factor
        value.YY_MOVE_OR_COPY< bool > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_compare_operator: // compare_operator
      case symbol_kind::S_sum_sub_operator: // sum_sub_operator
      case symbol_kind::S_multi_division_operator: // multi_division_operator
        value.YY_MOVE_OR_COPY< semantica::Operador > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_type: // type
        value.YY_MOVE_OR_COPY< semantica::Tipo > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_ID: // "id"
      case symbol_kind::S_CTE_INT: // "cte.int"
      case symbol_kind::S_CTE_FLOAT: // "cte.float"
      case symbol_kind::S_CTE_STRING: // "cte.string"
        value.YY_MOVE_OR_COPY< std::string > (YY_MOVE (that.value));
        break;

      default:
        break;
    }

#if 201103L <= YY_CPLUSPLUS
    // that is emptied.
    that.state = empty_state;
#endif
  }

  parser::stack_symbol_type::stack_symbol_type (state_type s, YY_MOVE_REF (symbol_type) that)
    : super_type (s, YY_MOVE (that.location))
  {
    switch (that.kind ())
    {
      case symbol_kind::S_id_factor: // id_factor
        value.move< bool > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_compare_operator: // compare_operator
      case symbol_kind::S_sum_sub_operator: // sum_sub_operator
      case symbol_kind::S_multi_division_operator: // multi_division_operator
        value.move< semantica::Operador > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_type: // type
        value.move< semantica::Tipo > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_ID: // "id"
      case symbol_kind::S_CTE_INT: // "cte.int"
      case symbol_kind::S_CTE_FLOAT: // "cte.float"
      case symbol_kind::S_CTE_STRING: // "cte.string"
        value.move< std::string > (YY_MOVE (that.value));
        break;

      default:
        break;
    }

    // that is emptied.
    that.kind_ = symbol_kind::S_YYEMPTY;
  }

#if YY_CPLUSPLUS < 201103L
  parser::stack_symbol_type&
  parser::stack_symbol_type::operator= (const stack_symbol_type& that)
  {
    state = that.state;
    switch (that.kind ())
    {
      case symbol_kind::S_id_factor: // id_factor
        value.copy< bool > (that.value);
        break;

      case symbol_kind::S_compare_operator: // compare_operator
      case symbol_kind::S_sum_sub_operator: // sum_sub_operator
      case symbol_kind::S_multi_division_operator: // multi_division_operator
        value.copy< semantica::Operador > (that.value);
        break;

      case symbol_kind::S_type: // type
        value.copy< semantica::Tipo > (that.value);
        break;

      case symbol_kind::S_ID: // "id"
      case symbol_kind::S_CTE_INT: // "cte.int"
      case symbol_kind::S_CTE_FLOAT: // "cte.float"
      case symbol_kind::S_CTE_STRING: // "cte.string"
        value.copy< std::string > (that.value);
        break;

      default:
        break;
    }

    location = that.location;
    return *this;
  }

  parser::stack_symbol_type&
  parser::stack_symbol_type::operator= (stack_symbol_type& that)
  {
    state = that.state;
    switch (that.kind ())
    {
      case symbol_kind::S_id_factor: // id_factor
        value.move< bool > (that.value);
        break;

      case symbol_kind::S_compare_operator: // compare_operator
      case symbol_kind::S_sum_sub_operator: // sum_sub_operator
      case symbol_kind::S_multi_division_operator: // multi_division_operator
        value.move< semantica::Operador > (that.value);
        break;

      case symbol_kind::S_type: // type
        value.move< semantica::Tipo > (that.value);
        break;

      case symbol_kind::S_ID: // "id"
      case symbol_kind::S_CTE_INT: // "cte.int"
      case symbol_kind::S_CTE_FLOAT: // "cte.float"
      case symbol_kind::S_CTE_STRING: // "cte.string"
        value.move< std::string > (that.value);
        break;

      default:
        break;
    }

    location = that.location;
    // that is emptied.
    that.state = empty_state;
    return *this;
  }
#endif

  template <typename Base>
  void
  parser::yy_destroy_ (const char* yymsg, basic_symbol<Base>& yysym) const
  {
    if (yymsg)
      YY_SYMBOL_PRINT (yymsg, yysym);
  }

#if YYDEBUG
  template <typename Base>
  void
  parser::yy_print_ (std::ostream& yyo, const basic_symbol<Base>& yysym) const
  {
    std::ostream& yyoutput = yyo;
    YY_USE (yyoutput);
    if (yysym.empty ())
      yyo << "empty symbol";
    else
      {
        symbol_kind_type yykind = yysym.kind ();
        yyo << (yykind < YYNTOKENS ? "token" : "nterm")
            << ' ' << yysym.name () << " ("
            << yysym.location << ": ";
        YY_USE (yykind);
        yyo << ')';
      }
  }
#endif

  void
  parser::yypush_ (const char* m, YY_MOVE_REF (stack_symbol_type) sym)
  {
    if (m)
      YY_SYMBOL_PRINT (m, sym);
    yystack_.push (YY_MOVE (sym));
  }

  void
  parser::yypush_ (const char* m, state_type s, YY_MOVE_REF (symbol_type) sym)
  {
#if 201103L <= YY_CPLUSPLUS
    yypush_ (m, stack_symbol_type (s, std::move (sym)));
#else
    stack_symbol_type ss (s, sym);
    yypush_ (m, ss);
#endif
  }

  void
  parser::yypop_ (int n) YY_NOEXCEPT
  {
    yystack_.pop (n);
  }

#if YYDEBUG
  std::ostream&
  parser::debug_stream () const
  {
    return *yycdebug_;
  }

  void
  parser::set_debug_stream (std::ostream& o)
  {
    yycdebug_ = &o;
  }


  parser::debug_level_type
  parser::debug_level () const
  {
    return yydebug_;
  }

  void
  parser::set_debug_level (debug_level_type l)
  {
    yydebug_ = l;
  }
#endif // YYDEBUG

  parser::state_type
  parser::yy_lr_goto_state_ (state_type yystate, int yysym)
  {
    int yyr = yypgoto_[yysym - YYNTOKENS] + yystate;
    if (0 <= yyr && yyr <= yylast_ && yycheck_[yyr] == yystate)
      return yytable_[yyr];
    else
      return yydefgoto_[yysym - YYNTOKENS];
  }

  bool
  parser::yy_pact_value_is_default_ (int yyvalue) YY_NOEXCEPT
  {
    return yyvalue == yypact_ninf_;
  }

  bool
  parser::yy_table_value_is_error_ (int yyvalue) YY_NOEXCEPT
  {
    return yyvalue == yytable_ninf_;
  }

  int
  parser::operator() ()
  {
    return parse ();
  }

  int
  parser::parse ()
  {
    int yyn;
    /// Length of the RHS of the rule being reduced.
    int yylen = 0;

    // Error handling.
    int yynerrs_ = 0;
    int yyerrstatus_ = 0;

    /// The lookahead symbol.
    symbol_type yyla;

    /// The locations where the error started and ended.
    stack_symbol_type yyerror_range[3];

    /// The return value of parse ().
    int yyresult;

#if YY_EXCEPTIONS
    try
#endif // YY_EXCEPTIONS
      {
    YYCDEBUG << "Starting parse\n";


    /* Initialize the stack.  The initial state will be set in
       yynewstate, since the latter expects the semantical and the
       location values to have been already stored, initialize these
       stacks with a primary value.  */
    yystack_.clear ();
    yypush_ (YY_NULLPTR, 0, YY_MOVE (yyla));

  /*-----------------------------------------------.
  | yynewstate -- push a new symbol on the stack.  |
  `-----------------------------------------------*/
  yynewstate:
    YYCDEBUG << "Entering state " << int (yystack_[0].state) << '\n';
    YY_STACK_PRINT ();

    // Accept?
    if (yystack_[0].state == yyfinal_)
      YYACCEPT;

    goto yybackup;


  /*-----------.
  | yybackup.  |
  `-----------*/
  yybackup:
    // Try to take a decision without lookahead.
    yyn = yypact_[+yystack_[0].state];
    if (yy_pact_value_is_default_ (yyn))
      goto yydefault;

    // Read a lookahead token.
    if (yyla.empty ())
      {
        YYCDEBUG << "Reading a token\n";
#if YY_EXCEPTIONS
        try
#endif // YY_EXCEPTIONS
          {
            symbol_type yylookahead (yylex ());
            yyla.move (yylookahead);
          }
#if YY_EXCEPTIONS
        catch (const syntax_error& yyexc)
          {
            YYCDEBUG << "Caught exception: " << yyexc.what() << '\n';
            error (yyexc);
            goto yyerrlab1;
          }
#endif // YY_EXCEPTIONS
      }
    YY_SYMBOL_PRINT ("Next token is", yyla);

    if (yyla.kind () == symbol_kind::S_YYerror)
    {
      // The scanner already issued an error message, process directly
      // to error recovery.  But do not keep the error token as
      // lookahead, it is too special and may lead us to an endless
      // loop in error recovery. */
      yyla.kind_ = symbol_kind::S_YYUNDEF;
      goto yyerrlab1;
    }

    /* If the proper action on seeing token YYLA.TYPE is to reduce or
       to detect an error, take that action.  */
    yyn += yyla.kind ();
    if (yyn < 0 || yylast_ < yyn || yycheck_[yyn] != yyla.kind ())
      {
        goto yydefault;
      }

    // Reduce or error.
    yyn = yytable_[yyn];
    if (yyn <= 0)
      {
        if (yy_table_value_is_error_ (yyn))
          goto yyerrlab;
        yyn = -yyn;
        goto yyreduce;
      }

    // Count tokens shifted since error; after three, turn off error status.
    if (yyerrstatus_)
      --yyerrstatus_;

    // Shift the lookahead token.
    yypush_ ("Shifting", state_type (yyn), YY_MOVE (yyla));
    goto yynewstate;


  /*-----------------------------------------------------------.
  | yydefault -- do the default action for the current state.  |
  `-----------------------------------------------------------*/
  yydefault:
    yyn = yydefact_[+yystack_[0].state];
    if (yyn == 0)
      goto yyerrlab;
    goto yyreduce;


  /*-----------------------------.
  | yyreduce -- do a reduction.  |
  `-----------------------------*/
  yyreduce:
    yylen = yyr2_[yyn];
    {
      stack_symbol_type yylhs;
      yylhs.state = yy_lr_goto_state_ (yystack_[yylen].state, yyr1_[yyn]);
      /* Variants are always initialized to an empty instance of the
         correct type. The default '$$ = $1' action is NOT applied
         when using variants.  */
      switch (yyr1_[yyn])
    {
      case symbol_kind::S_id_factor: // id_factor
        yylhs.value.emplace< bool > ();
        break;

      case symbol_kind::S_compare_operator: // compare_operator
      case symbol_kind::S_sum_sub_operator: // sum_sub_operator
      case symbol_kind::S_multi_division_operator: // multi_division_operator
        yylhs.value.emplace< semantica::Operador > ();
        break;

      case symbol_kind::S_type: // type
        yylhs.value.emplace< semantica::Tipo > ();
        break;

      case symbol_kind::S_ID: // "id"
      case symbol_kind::S_CTE_INT: // "cte.int"
      case symbol_kind::S_CTE_FLOAT: // "cte.float"
      case symbol_kind::S_CTE_STRING: // "cte.string"
        yylhs.value.emplace< std::string > ();
        break;

      default:
        break;
    }


      // Default location.
      {
        stack_type::slice range (yystack_, yylen);
        YYLLOC_DEFAULT (yylhs.location, range, yylen);
        yyerror_range[1].location = yylhs.location;
      }

      // Perform the reduction.
      YY_REDUCE_PRINT (yyn);
#if YY_EXCEPTIONS
      try
#endif // YY_EXCEPTIONS
        {
          switch (yyn)
            {
  case 2: // $@1: %empty
#line 121 "parser.y"
                                  { NP(sem.np1_inicio_programa(yystack_[0].value.as < std::string > (), pos(yystack_[0].location)))
                                    NP(gen.np26_goto_main()) }
#line 669 "parser.cpp"
    break;

  case 3: // $@2: %empty
#line 124 "parser.y"
                                  { NP(gen.np27_inicio_main()) }
#line 675 "parser.cpp"
    break;

  case 4: // programa: "program" "id" $@1 ";" dec_var dec_funcs "main" $@2 body "end"
#line 126 "parser.y"
                                  { NP(gen.np28_fin_programa())
                                    NP(sem.np8_fin_programa()) }
#line 682 "parser.cpp"
    break;

  case 8: // $@3: %empty
#line 141 "parser.y"
                                  { NP(sem.np3_alta_variables(yystack_[0].value.as < semantica::Tipo > ())) }
#line 688 "parser.cpp"
    break;

  case 12: // $@4: %empty
#line 151 "parser.y"
                                  { NP(sem.np2_id_pendiente(yystack_[0].value.as < std::string > (), pos(yystack_[0].location))) }
#line 694 "parser.cpp"
    break;

  case 15: // $@5: %empty
#line 157 "parser.y"
                                  { NP(sem.np2_id_pendiente(yystack_[0].value.as < std::string > (), pos(yystack_[0].location))) }
#line 700 "parser.cpp"
    break;

  case 17: // type: "int"
#line 162 "parser.y"
                                  { yylhs.value.as < semantica::Tipo > () = semantica::Tipo::Int; }
#line 706 "parser.cpp"
    break;

  case 18: // type: "float"
#line 163 "parser.y"
                                  { yylhs.value.as < semantica::Tipo > () = semantica::Tipo::Float; }
#line 712 "parser.cpp"
    break;

  case 21: // $@6: %empty
#line 173 "parser.y"
                                  { NP(sem.np4_tipo_retorno(semantica::Tipo::Void)) }
#line 718 "parser.cpp"
    break;

  case 23: // $@7: %empty
#line 175 "parser.y"
                                  { NP(sem.np4_tipo_retorno(yystack_[0].value.as < semantica::Tipo > ())) }
#line 724 "parser.cpp"
    break;

  case 25: // $@8: %empty
#line 180 "parser.y"
                                  { NP(sem.np5_inicio_funcion(yystack_[0].value.as < std::string > (), pos(yystack_[0].location))) }
#line 730 "parser.cpp"
    break;

  case 26: // $@9: %empty
#line 182 "parser.y"
                                  { NP(gen.np29_inicio_cuerpo()) }
#line 736 "parser.cpp"
    break;

  case 27: // $@10: %empty
#line 184 "parser.y"
                                  { NP(gen.np30_endfunc()) }
#line 742 "parser.cpp"
    break;

  case 28: // $@11: %empty
#line 185 "parser.y"
                                  { NP(sem.np7_fin_funcion()) }
#line 748 "parser.cpp"
    break;

  case 31: // $@12: %empty
#line 191 "parser.y"
                                  { NP(sem.np6_alta_parametro(yystack_[2].value.as < std::string > (), yystack_[0].value.as < semantica::Tipo > (), pos(yystack_[2].location))) }
#line 754 "parser.cpp"
    break;

  case 45: // $@13: %empty
#line 221 "parser.y"
                                  { NP(gen.np20_id_estatuto(yystack_[0].value.as < std::string > (), pos(yystack_[0].location))) }
#line 760 "parser.cpp"
    break;

  case 47: // $@14: %empty
#line 226 "parser.y"
                                  { NP(gen.np21_asignacion()) }
#line 766 "parser.cpp"
    break;

  case 48: // $@15: %empty
#line 227 "parser.y"
                                  { NP(gen.np22_fin_asignacion()) }
#line 772 "parser.cpp"
    break;

  case 50: // $@16: %empty
#line 229 "parser.y"
                                  { NP(gen.np38_inicio_llamada()) }
#line 778 "parser.cpp"
    break;

  case 51: // $@17: %empty
#line 231 "parser.y"
                                  { NP(gen.np40_fin_llamada()) }
#line 784 "parser.cpp"
    break;

  case 53: // $@18: %empty
#line 237 "parser.y"
                                  { NP(gen.np31_gotof_if(pos(yystack_[1].location))) }
#line 790 "parser.cpp"
    break;

  case 54: // $@19: %empty
#line 238 "parser.y"
                                  { NP(gen.np33_fin_if()) }
#line 796 "parser.cpp"
    break;

  case 57: // $@20: %empty
#line 244 "parser.y"
                                  { NP(gen.np32_else()) }
#line 802 "parser.cpp"
    break;

  case 59: // $@21: %empty
#line 249 "parser.y"
                                  { NP(gen.np34_inicio_while()) }
#line 808 "parser.cpp"
    break;

  case 60: // $@22: %empty
#line 251 "parser.y"
                                  { NP(gen.np35_gotof_while(pos(yystack_[1].location))) }
#line 814 "parser.cpp"
    break;

  case 61: // $@23: %empty
#line 252 "parser.y"
                                  { NP(gen.np36_fin_while()) }
#line 820 "parser.cpp"
    break;

  case 63: // $@24: %empty
#line 260 "parser.y"
                                  { NP(gen.np42_return(pos(yystack_[1].location))) }
#line 826 "parser.cpp"
    break;

  case 67: // $@25: %empty
#line 271 "parser.y"
                                  { NP(gen.np39_parametro(pos(yystack_[0].location))) }
#line 832 "parser.cpp"
    break;

  case 73: // print_item: expresion
#line 289 "parser.y"
                                  { NP(gen.np23_print_expresion()) }
#line 838 "parser.cpp"
    break;

  case 74: // print_item: "cte.string"
#line 290 "parser.y"
                                  { NP(gen.np24_print_letrero(yystack_[0].value.as < std::string > ())) }
#line 844 "parser.cpp"
    break;

  case 77: // $@26: %empty
#line 299 "parser.y"
                                  { NP(gen.np25_read(yystack_[0].value.as < std::string > (), pos(yystack_[0].location))) }
#line 850 "parser.cpp"
    break;

  case 81: // $@27: %empty
#line 310 "parser.y"
                                  { NP(gen.np16_relacional(yystack_[0].value.as < semantica::Operador > ())) }
#line 856 "parser.cpp"
    break;

  case 82: // compare_exp: compare_operator $@27 exp
#line 311 "parser.y"
                                  { NP(gen.np17_fin_relacional(pos(yystack_[0].location))) }
#line 862 "parser.cpp"
    break;

  case 83: // compare_operator: ">"
#line 315 "parser.y"
                                  { yylhs.value.as < semantica::Operador > () = semantica::Operador::Mayor; }
#line 868 "parser.cpp"
    break;

  case 84: // compare_operator: "<"
#line 316 "parser.y"
                                  { yylhs.value.as < semantica::Operador > () = semantica::Operador::Menor; }
#line 874 "parser.cpp"
    break;

  case 85: // compare_operator: "!="
#line 317 "parser.y"
                                  { yylhs.value.as < semantica::Operador > () = semantica::Operador::Diferente; }
#line 880 "parser.cpp"
    break;

  case 86: // $@28: %empty
#line 321 "parser.y"
                                  { NP(gen.np15_fin_termino(pos(yystack_[0].location))) }
#line 886 "parser.cpp"
    break;

  case 89: // $@29: %empty
#line 327 "parser.y"
                                  { NP(gen.np12_suma_resta(yystack_[0].value.as < semantica::Operador > ())) }
#line 892 "parser.cpp"
    break;

  case 91: // sum_sub_operator: "+"
#line 332 "parser.y"
                                  { yylhs.value.as < semantica::Operador > () = semantica::Operador::Suma; }
#line 898 "parser.cpp"
    break;

  case 92: // sum_sub_operator: "-"
#line 333 "parser.y"
                                  { yylhs.value.as < semantica::Operador > () = semantica::Operador::Resta; }
#line 904 "parser.cpp"
    break;

  case 93: // $@30: %empty
#line 337 "parser.y"
                                  { NP(gen.np14_fin_factor(pos(yystack_[0].location))) }
#line 910 "parser.cpp"
    break;

  case 96: // $@31: %empty
#line 343 "parser.y"
                                  { NP(gen.np13_mult_div(yystack_[0].value.as < semantica::Operador > ())) }
#line 916 "parser.cpp"
    break;

  case 98: // multi_division_operator: "*"
#line 348 "parser.y"
                                  { yylhs.value.as < semantica::Operador > () = semantica::Operador::Mult; }
#line 922 "parser.cpp"
    break;

  case 99: // multi_division_operator: "/"
#line 349 "parser.y"
                                  { yylhs.value.as < semantica::Operador > () = semantica::Operador::Div; }
#line 928 "parser.cpp"
    break;

  case 100: // $@32: %empty
#line 354 "parser.y"
                                  { NP(gen.np18_abre_parentesis()) }
#line 934 "parser.cpp"
    break;

  case 101: // factor: "(" $@32 expresion ")"
#line 356 "parser.y"
                                  { NP(gen.np19_cierra_parentesis()) }
#line 940 "parser.cpp"
    break;

  case 102: // $@33: %empty
#line 357 "parser.y"
                                  { NP(gen.np37_id_factor(yystack_[0].value.as < std::string > (), pos(yystack_[0].location))) }
#line 946 "parser.cpp"
    break;

  case 103: // factor: "id" $@33 id_factor
#line 358 "parser.y"
                                  { if (yystack_[0].value.as < bool > ()) { NP(gen.np41_resultado_llamada(pos(yystack_[2].location))) }
                                    else    { NP(gen.np9_operando_id(yystack_[2].value.as < std::string > (), pos(yystack_[2].location))) } }
#line 953 "parser.cpp"
    break;

  case 105: // factor: sum_sub_operator id_cte
#line 361 "parser.y"
                                  { NP(gen.np11_signo(yystack_[1].value.as < semantica::Operador > (), pos(yystack_[0].location))) }
#line 959 "parser.cpp"
    break;

  case 106: // $@34: %empty
#line 366 "parser.y"
                                  { NP(gen.np38_inicio_llamada()) }
#line 965 "parser.cpp"
    break;

  case 107: // $@35: %empty
#line 368 "parser.y"
                                  { NP(gen.np40_fin_llamada()) }
#line 971 "parser.cpp"
    break;

  case 108: // id_factor: "(" $@34 if_expresiones ")" $@35 ";"
#line 369 "parser.y"
                                  { yylhs.value.as < bool > () = true; }
#line 977 "parser.cpp"
    break;

  case 109: // id_factor: %empty
#line 370 "parser.y"
                                  { yylhs.value.as < bool > () = false; }
#line 983 "parser.cpp"
    break;

  case 110: // id_cte: "id"
#line 375 "parser.y"
                                  { NP(gen.np9_operando_id(yystack_[0].value.as < std::string > (), pos(yystack_[0].location))) }
#line 989 "parser.cpp"
    break;

  case 112: // cte: "cte.int"
#line 381 "parser.y"
                                  { NP(gen.np10_operando_cte(yystack_[0].value.as < std::string > (), semantica::Tipo::Int)) }
#line 995 "parser.cpp"
    break;

  case 113: // cte: "cte.float"
#line 382 "parser.y"
                                  { NP(gen.np10_operando_cte(yystack_[0].value.as < std::string > (), semantica::Tipo::Float)) }
#line 1001 "parser.cpp"
    break;


#line 1005 "parser.cpp"

            default:
              break;
            }
        }
#if YY_EXCEPTIONS
      catch (const syntax_error& yyexc)
        {
          YYCDEBUG << "Caught exception: " << yyexc.what() << '\n';
          error (yyexc);
          YYERROR;
        }
#endif // YY_EXCEPTIONS
      YY_SYMBOL_PRINT ("-> $$ =", yylhs);
      yypop_ (yylen);
      yylen = 0;

      // Shift the result of the reduction.
      yypush_ (YY_NULLPTR, YY_MOVE (yylhs));
    }
    goto yynewstate;


  /*--------------------------------------.
  | yyerrlab -- here on detecting error.  |
  `--------------------------------------*/
  yyerrlab:
    // If not already recovering from an error, report this error.
    if (!yyerrstatus_)
      {
        ++yynerrs_;
        context yyctx (*this, yyla);
        report_syntax_error (yyctx);
      }


    yyerror_range[1].location = yyla.location;
    if (yyerrstatus_ == 3)
      {
        /* If just tried and failed to reuse lookahead token after an
           error, discard it.  */

        // Return failure if at end of input.
        if (yyla.kind () == symbol_kind::S_YYEOF)
          YYABORT;
        else if (!yyla.empty ())
          {
            yy_destroy_ ("Error: discarding", yyla);
            yyla.clear ();
          }
      }

    // Else will try to reuse lookahead token after shifting the error token.
    goto yyerrlab1;


  /*---------------------------------------------------.
  | yyerrorlab -- error raised explicitly by YYERROR.  |
  `---------------------------------------------------*/
  yyerrorlab:
    /* Pacify compilers when the user code never invokes YYERROR and
       the label yyerrorlab therefore never appears in user code.  */
    if (false)
      YYERROR;

    /* Do not reclaim the symbols of the rule whose action triggered
       this YYERROR.  */
    yypop_ (yylen);
    yylen = 0;
    YY_STACK_PRINT ();
    goto yyerrlab1;


  /*-------------------------------------------------------------.
  | yyerrlab1 -- common code for both syntax error and YYERROR.  |
  `-------------------------------------------------------------*/
  yyerrlab1:
    yyerrstatus_ = 3;   // Each real token shifted decrements this.
    // Pop stack until we find a state that shifts the error token.
    for (;;)
      {
        yyn = yypact_[+yystack_[0].state];
        if (!yy_pact_value_is_default_ (yyn))
          {
            yyn += symbol_kind::S_YYerror;
            if (0 <= yyn && yyn <= yylast_
                && yycheck_[yyn] == symbol_kind::S_YYerror)
              {
                yyn = yytable_[yyn];
                if (0 < yyn)
                  break;
              }
          }

        // Pop the current state because it cannot handle the error token.
        if (yystack_.size () == 1)
          YYABORT;

        yyerror_range[1].location = yystack_[0].location;
        yy_destroy_ ("Error: popping", yystack_[0]);
        yypop_ ();
        YY_STACK_PRINT ();
      }
    {
      stack_symbol_type error_token;

      yyerror_range[2].location = yyla.location;
      YYLLOC_DEFAULT (error_token.location, yyerror_range, 2);

      // Shift the error token.
      error_token.state = state_type (yyn);
      yypush_ ("Shifting", YY_MOVE (error_token));
    }
    goto yynewstate;


  /*-------------------------------------.
  | yyacceptlab -- YYACCEPT comes here.  |
  `-------------------------------------*/
  yyacceptlab:
    yyresult = 0;
    goto yyreturn;


  /*-----------------------------------.
  | yyabortlab -- YYABORT comes here.  |
  `-----------------------------------*/
  yyabortlab:
    yyresult = 1;
    goto yyreturn;


  /*-----------------------------------------------------.
  | yyreturn -- parsing is finished, return the result.  |
  `-----------------------------------------------------*/
  yyreturn:
    if (!yyla.empty ())
      yy_destroy_ ("Cleanup: discarding lookahead", yyla);

    /* Do not reclaim the symbols of the rule whose action triggered
       this YYABORT or YYACCEPT.  */
    yypop_ (yylen);
    YY_STACK_PRINT ();
    while (1 < yystack_.size ())
      {
        yy_destroy_ ("Cleanup: popping", yystack_[0]);
        yypop_ ();
      }

    return yyresult;
  }
#if YY_EXCEPTIONS
    catch (...)
      {
        YYCDEBUG << "Exception caught: cleaning lookahead and stack\n";
        // Do not try to display the values of the reclaimed symbols,
        // as their printers might throw an exception.
        if (!yyla.empty ())
          yy_destroy_ (YY_NULLPTR, yyla);

        while (1 < yystack_.size ())
          {
            yy_destroy_ (YY_NULLPTR, yystack_[0]);
            yypop_ ();
          }
        throw;
      }
#endif // YY_EXCEPTIONS
  }

  void
  parser::error (const syntax_error& yyexc)
  {
    error (yyexc.location, yyexc.what ());
  }

  const char *
  parser::symbol_name (symbol_kind_type yysymbol)
  {
    static const char *const yy_sname[] =
    {
    "end of file", "error", "invalid token", "program", "main", "end",
  "var", "int", "float", "if", "else", "while", "do", "print", "read",
  "void", "return", "id", "cte.int", "cte.float", "cte.string", "=", "+",
  "-", ">", "<", "!=", "*", "/", ";", ":", ",", "(", ")", "{", "}", "[",
  "]", "$accept", "programa", "$@1", "$@2", "dec_var", "var", "multi_var",
  "$@3", "another_var", "id", "$@4", "more_id", "$@5", "type", "body",
  "dec_funcs", "$@6", "$@7", "funcs", "$@8", "$@9", "$@10", "$@11",
  "param", "$@12", "multi_param", "statements", "multi_statements",
  "statement", "a_f", "$@13", "assign_fcall", "$@14", "$@15", "$@16",
  "$@17", "condition", "$@18", "$@19", "else_statement", "$@20", "cycle",
  "$@21", "$@22", "$@23", "return_stmt", "$@24", "if_expresiones",
  "expresiones", "$@25", "multi_expresion", "print", "obj_to_print",
  "print_item", "more_print", "read", "$@26", "expresion", "compare_exp",
  "$@27", "compare_operator", "exp", "$@28", "more_termino", "$@29",
  "sum_sub_operator", "termino", "$@30", "multi_factor", "$@31",
  "multi_division_operator", "factor", "$@32", "$@33", "id_factor", "$@34",
  "$@35", "id_cte", "cte", YY_NULLPTR
    };
    return yy_sname[yysymbol];
  }



  // parser::context.
  parser::context::context (const parser& yyparser, const symbol_type& yyla)
    : yyparser_ (yyparser)
    , yyla_ (yyla)
  {}

  int
  parser::context::expected_tokens (symbol_kind_type yyarg[], int yyargn) const
  {
    // Actual number of expected tokens
    int yycount = 0;

    const int yyn = yypact_[+yyparser_.yystack_[0].state];
    if (!yy_pact_value_is_default_ (yyn))
      {
        /* Start YYX at -YYN if negative to avoid negative indexes in
           YYCHECK.  In other words, skip the first -YYN actions for
           this state because they are default actions.  */
        const int yyxbegin = yyn < 0 ? -yyn : 0;
        // Stay within bounds of both yycheck and yytname.
        const int yychecklim = yylast_ - yyn + 1;
        const int yyxend = yychecklim < YYNTOKENS ? yychecklim : YYNTOKENS;
        for (int yyx = yyxbegin; yyx < yyxend; ++yyx)
          if (yycheck_[yyx + yyn] == yyx && yyx != symbol_kind::S_YYerror
              && !yy_table_value_is_error_ (yytable_[yyx + yyn]))
            {
              if (!yyarg)
                ++yycount;
              else if (yycount == yyargn)
                return 0;
              else
                yyarg[yycount++] = YY_CAST (symbol_kind_type, yyx);
            }
      }

    if (yyarg && yycount == 0 && 0 < yyargn)
      yyarg[0] = symbol_kind::S_YYEMPTY;
    return yycount;
  }








  const short parser::yypact_ninf_ = -128;

  const signed char parser::yytable_ninf_ = -1;

  const short
  parser::yypact_[] =
  {
       6,   -11,    12,  -128,  -128,    -2,    48,     1,    21,  -128,
    -128,  -128,     4,  -128,  -128,  -128,  -128,    36,    26,    30,
      41,    41,  -128,    43,  -128,  -128,  -128,  -128,  -128,    29,
    -128,    32,    33,    -6,    59,    26,     1,    49,    35,  -128,
      38,    39,     3,  -128,    -6,    37,    -6,  -128,  -128,  -128,
    -128,  -128,  -128,  -128,  -128,  -128,  -128,    44,    40,     3,
      45,    27,    51,  -128,  -128,  -128,  -128,  -128,  -128,  -128,
     -10,    34,  -128,  -128,  -128,    -8,    42,  -128,  -128,  -128,
      30,    46,    47,     3,  -128,    52,    50,  -128,  -128,    54,
       3,    55,  -128,  -128,  -128,  -128,  -128,  -128,  -128,  -128,
      20,    28,  -128,  -128,  -128,  -128,  -128,    48,  -128,    56,
      58,    27,  -128,    57,  -128,  -128,    60,  -128,     3,  -128,
    -128,  -128,  -128,  -128,  -128,     3,     3,    61,  -128,    -6,
    -128,  -128,  -128,    62,     3,  -128,  -128,     3,     3,  -128,
      63,  -128,  -128,    49,  -128,    29,    65,    64,  -128,    66,
    -128,  -128,    68,  -128,    67,  -128,    69,  -128,  -128,    -6,
    -128,  -128,    71,     3,  -128,  -128,    -6,    72,  -128,    73,
    -128,  -128,    74,  -128,  -128,    75,  -128,  -128,  -128,    21,
    -128
  };

  const signed char
  parser::yydefact_[] =
  {
       0,     0,     0,     2,     1,     0,     5,     0,    20,     6,
      12,     7,     0,    17,    18,    21,    23,     0,    14,     0,
       0,     0,     3,     0,    13,     8,    25,    22,    24,     0,
      15,     0,     0,     0,     0,    14,    10,    30,     0,    59,
       0,     0,     0,    45,     0,     0,    36,    38,    39,    40,
      43,    41,    42,     4,    16,    11,     9,     0,     0,     0,
       0,     0,     0,   102,   112,   113,    91,    92,   100,    63,
      80,     0,    86,    93,   104,     0,     0,    19,    37,    35,
       0,     0,     0,     0,    74,     0,    75,    73,    77,   109,
       0,     0,    83,    84,    85,    79,    81,   110,   105,   111,
      88,    95,    47,    50,    46,    44,    31,     5,    53,     0,
       0,     0,    72,     0,   106,   103,     0,    64,     0,    87,
      89,    98,    99,    94,    96,     0,    65,    33,    26,     0,
      60,    71,    76,     0,    65,   101,    82,     0,     0,    48,
       0,    66,    67,    30,    32,     0,    56,     0,    78,     0,
      90,    97,     0,    51,    69,    34,     0,    57,    54,     0,
     107,    49,     0,     0,    68,    27,     0,     0,    61,     0,
      52,    70,     0,    58,    55,     0,   108,    28,    62,    20,
      29
  };

  const short
  parser::yypgoto_[] =
  {
    -128,  -128,  -128,  -128,   -29,  -128,    76,  -128,  -128,  -128,
    -128,    53,  -128,   -18,   -51,   -84,  -128,  -128,    84,  -128,
    -128,  -128,  -128,   -36,  -128,  -128,   -13,  -128,  -127,  -128,
    -128,  -128,  -128,  -128,  -128,  -128,  -128,  -128,  -128,  -128,
    -128,  -128,  -128,  -128,  -128,  -128,  -128,   -26,   -54,  -128,
    -128,  -128,    -1,  -128,  -128,  -128,  -128,   -42,  -128,  -128,
    -128,  -114,  -128,  -128,  -128,    11,   -25,  -128,  -128,  -128,
    -128,  -128,  -128,  -128,  -128,  -128,  -128,  -128,    70
  };

  const unsigned char
  parser::yydefgoto_[] =
  {
       0,     2,     5,    29,     8,     9,    11,    31,    56,    12,
      18,    24,    35,    16,    34,    17,    20,    21,    27,    32,
     145,   172,   179,    58,   127,   144,    45,    79,    46,    47,
      75,   104,   125,   152,   126,   162,    48,   129,   167,   158,
     166,    49,    60,   147,   175,    50,    91,   140,   141,   154,
     164,    51,    85,    86,   112,    52,   113,   142,    95,   118,
      96,    70,   100,   119,   137,    71,    72,   101,   123,   138,
     124,    73,    90,    89,   115,   134,   169,    98,    74
  };

  const unsigned char
  parser::yytable_[] =
  {
      69,    25,   146,    38,   136,    39,     3,    40,    41,     1,
      42,    43,     4,   102,    92,    93,    94,    82,    10,    87,
      63,    64,    65,   150,   103,    66,    67,     6,    13,    14,
      44,    76,   168,    78,    19,    68,    15,    13,    14,   173,
      22,   109,    66,    67,    63,    64,    65,    84,   116,    66,
      67,    97,    64,    65,     7,   121,   122,    23,    26,    68,
      30,    36,   106,    33,    53,    37,    57,    59,    88,    87,
      61,    62,    77,    81,    80,   157,   159,    83,   128,   105,
     108,   111,   107,   139,   117,   110,   114,   131,    54,   130,
     133,   148,   143,   135,   156,   180,   153,   161,   163,   160,
     170,   174,   176,   177,   178,    28,   165,   155,   149,   171,
     132,   120,    55,   151,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,    99
  };

  const short
  parser::yycheck_[] =
  {
      42,    19,   129,     9,   118,    11,    17,    13,    14,     3,
      16,    17,     0,    21,    24,    25,    26,    59,    17,    61,
      17,    18,    19,   137,    32,    22,    23,    29,     7,     8,
      36,    44,   159,    46,    30,    32,    15,     7,     8,   166,
       4,    83,    22,    23,    17,    18,    19,    20,    90,    22,
      23,    17,    18,    19,     6,    27,    28,    31,    17,    32,
      17,    29,    80,    34,     5,    32,    17,    32,    17,   111,
      32,    32,    35,    33,    30,    10,    12,    32,   107,    37,
      33,    31,    36,   125,    29,    33,    32,    29,    35,    33,
      33,    29,    31,    33,   145,   179,    33,    29,    31,    33,
      29,    29,    29,    29,    29,    21,    37,   143,   134,   163,
     111,   100,    36,   138,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    71
  };

  const signed char
  parser::yystos_[] =
  {
       0,     3,    39,    17,     0,    40,    29,     6,    42,    43,
      17,    44,    47,     7,     8,    15,    51,    53,    48,    30,
      54,    55,     4,    31,    49,    51,    17,    56,    56,    41,
      17,    45,    57,    34,    52,    50,    29,    32,     9,    11,
      13,    14,    16,    17,    36,    64,    66,    67,    74,    79,
      83,    89,    93,     5,    49,    44,    46,    17,    61,    32,
      80,    32,    32,    17,    18,    19,    22,    23,    32,    95,
      99,   103,   104,   109,   116,    68,    64,    35,    64,    65,
      30,    33,    95,    32,    20,    90,    91,    95,    17,   111,
     110,    84,    24,    25,    26,    96,    98,    17,   115,   116,
     100,   105,    21,    32,    69,    37,    51,    36,    33,    95,
      33,    31,    92,    94,    32,   112,    95,    29,    97,   101,
     103,    27,    28,   106,   108,    70,    72,    62,    42,    75,
      33,    29,    90,    33,   113,    33,    99,   102,   107,    95,
      85,    86,    95,    31,    63,    58,    66,    81,    29,    85,
      99,   104,    71,    33,    87,    61,    52,    10,    77,    12,
      33,    29,    73,    31,    88,    37,    78,    76,    66,   114,
      29,    86,    59,    66,    29,    82,    29,    29,    29,    60,
      53
  };

  const signed char
  parser::yyr1_[] =
  {
       0,    38,    40,    41,    39,    42,    42,    43,    45,    44,
      46,    46,    48,    47,    49,    50,    49,    51,    51,    52,
      53,    54,    53,    55,    53,    57,    58,    59,    60,    56,
      61,    62,    61,    63,    63,    64,    65,    65,    66,    66,
      66,    66,    66,    66,    66,    68,    67,    70,    71,    69,
      72,    73,    69,    75,    76,    74,    77,    78,    77,    80,
      81,    82,    79,    84,    83,    85,    85,    87,    86,    88,
      88,    89,    90,    91,    91,    92,    92,    94,    93,    95,
      96,    97,    96,    98,    98,    98,   100,    99,   101,   102,
     101,   103,   103,   105,   104,   106,   107,   106,   108,   108,
     110,   109,   111,   109,   109,   109,   113,   114,   112,   112,
     115,   115,   116,   116
  };

  const signed char
  parser::yyr2_[] =
  {
       0,     2,     0,     0,    10,     0,     1,     2,     0,     6,
       0,     1,     0,     3,     0,     0,     4,     1,     1,     3,
       0,     0,     3,     0,     3,     0,     0,     0,     0,    14,
       0,     0,     5,     0,     2,     2,     0,     1,     1,     1,
       1,     1,     1,     1,     3,     0,     3,     0,     0,     5,
       0,     0,     6,     0,     0,     9,     0,     0,     3,     0,
       0,     0,    10,     0,     4,     0,     1,     0,     3,     0,
       2,     5,     2,     1,     1,     0,     2,     0,     6,     2,
       0,     0,     3,     1,     1,     1,     0,     3,     0,     0,
       3,     1,     1,     0,     3,     0,     0,     3,     1,     1,
       0,     4,     0,     3,     1,     2,     0,     0,     6,     0,
       1,     1,     1,     1
  };




#if YYDEBUG
  const short
  parser::yyrline_[] =
  {
       0,   121,   121,   124,   121,   132,   133,   137,   141,   141,
     146,   147,   151,   151,   156,   157,   157,   162,   163,   167,
     172,   173,   173,   175,   175,   180,   182,   184,   185,   180,
     190,   191,   191,   196,   197,   202,   206,   207,   211,   212,
     213,   214,   215,   216,   217,   221,   221,   226,   227,   226,
     229,   231,   229,   237,   238,   236,   243,   244,   244,   249,
     251,   252,   249,   260,   260,   265,   266,   271,   271,   276,
     277,   281,   285,   289,   290,   294,   295,   299,   299,   305,
     309,   310,   310,   315,   316,   317,   321,   321,   326,   327,
     327,   332,   333,   337,   337,   342,   343,   343,   348,   349,
     354,   354,   357,   357,   360,   361,   366,   368,   366,   370,
     375,   376,   381,   382
  };

  void
  parser::yy_stack_print_ () const
  {
    *yycdebug_ << "Stack now";
    for (stack_type::const_iterator
           i = yystack_.begin (),
           i_end = yystack_.end ();
         i != i_end; ++i)
      *yycdebug_ << ' ' << int (i->state);
    *yycdebug_ << '\n';
  }

  void
  parser::yy_reduce_print_ (int yyrule) const
  {
    int yylno = yyrline_[yyrule];
    int yynrhs = yyr2_[yyrule];
    // Print the symbols being reduced, and their result.
    *yycdebug_ << "Reducing stack by rule " << yyrule - 1
               << " (line " << yylno << "):\n";
    // The symbols being reduced.
    for (int yyi = 0; yyi < yynrhs; yyi++)
      YY_SYMBOL_PRINT ("   $" << yyi + 1 << " =",
                       yystack_[(yynrhs) - (yyi + 1)]);
  }
#endif // YYDEBUG


} // yy
#line 1483 "parser.cpp"

#line 385 "parser.y"


/* ---------------- Reporte de errores ---------------- */

static void imprime_posicion(std::ostream& os, const yy::location& l)
{
  os << "Línea " << l.begin.line << ", columna " << l.begin.column;
}

/* Nombre legible de un token: palabras y símbolos entre comillas. */
static std::string nombre(yy::parser::symbol_kind_type k)
{
  using S = yy::parser::symbol_kind;
  switch (k) {
    case S::S_YYEOF:      return "fin de archivo";
    case S::S_ID:
    case S::S_CTE_INT:
    case S::S_CTE_FLOAT:
    case S::S_CTE_STRING: return yy::parser::symbol_name(k);
    default:              return std::string("'") + yy::parser::symbol_name(k) + "'";
  }
}

/* Errores léxicos (lanzados desde el lexer) y otros errores. */
void yy::parser::error(const location_type& l, const std::string& msg)
{
  imprime_posicion(std::cerr, l);
  std::cerr << ": " << msg << '\n';
}

/* Errores de sintaxis: "se encontró X, se esperaba Y". */
void yy::parser::report_syntax_error(const context& ctx) const
{
  imprime_posicion(std::cerr, ctx.location());
  std::cerr << ": error de sintaxis";

  if (!ctx.lookahead().empty())
    std::cerr << ", se encontró " << nombre(ctx.token());

  /* Si hay más de MAX tokens posibles, Bison no regresa ninguno.
     Con return, al inicio de un estatuto hay 7 (if while print read return id [). */
  enum { MAX = 8 };
  symbol_kind_type esperados[MAX];
  int n = ctx.expected_tokens(esperados, MAX);
  for (int i = 0; i < n; ++i)
    std::cerr << (i == 0 ? ", se esperaba " : " o ") << nombre(esperados[i]);

  std::cerr << '\n';
}
