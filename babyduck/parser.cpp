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
#line 27 "parser.y"

  /* El código que genera Bison declara yynerrs_ y no lo usa;
     clang (macOS) lo marca como advertencia. Se silencia solo aquí. */
  #pragma GCC diagnostic ignored "-Wunused-but-set-variable"

#line 45 "parser.cpp"




#include "parser.hpp"


// Unqualified %code blocks.
#line 44 "parser.y"

  #include <iostream>

#line 58 "parser.cpp"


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
#line 150 "parser.cpp"

  /// Build a parser object.
  parser::parser ()
#if YYDEBUG
    : yydebug_ (false),
      yycdebug_ (&std::cerr)
#else

#endif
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

#line 576 "parser.cpp"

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
  "void", "id", "cte.int", "cte.float", "cte.string", "=", "+", "-", ">",
  "<", "!=", "*", "/", ";", ":", ",", "(", ")", "{", "}", "[", "]",
  "$accept", "programa", "dec_var", "var", "multi_var", "another_var",
  "id", "more_id", "type", "body", "dec_funcs", "funcs", "param",
  "multi_param", "statements", "multi_statements", "statement", "a_f",
  "assign_fcall", "condition", "else_statement", "cycle", "if_expresiones",
  "expresiones", "multi_expresion", "print", "obj_to_print", "print_item",
  "more_print", "read", "expresion", "compare_exp", "compare_operator",
  "exp", "more_termino", "sum_sub_operator", "termino", "multi_factor",
  "multi_division_operator", "factor", "id_factor", "id_cte", "cte", YY_NULLPTR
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








  const signed char parser::yypact_ninf_ = -91;

  const signed char parser::yytable_ninf_ = -1;

  const signed char
  parser::yypact_[] =
  {
       5,    14,    38,    21,   -91,    48,    39,    18,   -91,    27,
     -91,    31,   -91,   -91,    42,    42,    52,    45,   -91,    40,
      32,   -91,   -91,    33,    27,    34,    49,    -4,    59,   -91,
      39,    41,    35,    37,    43,    44,    46,     1,    -4,    47,
      -4,   -91,   -91,   -91,   -91,   -91,   -91,   -91,   -91,    40,
      36,     6,     6,    -2,    53,     6,     6,   -91,    50,   -91,
     -91,   -91,    54,    48,    51,   -91,   -91,   -91,   -91,     6,
      55,    17,    28,    29,    26,   -91,    56,   -91,    57,    60,
     -91,    61,    63,    62,   -91,    65,   -91,    49,   -91,    33,
       6,   -91,    64,    -4,   -91,   -91,   -91,   -91,     6,   -91,
     -91,   -91,   -91,     6,   -91,   -91,   -91,     6,    66,    69,
      -2,   -91,    70,   -91,    71,     6,   -91,   -91,    67,    68,
     -91,    73,   -91,   -91,   -91,    -4,   -91,   -91,   -91,   -91,
     -91,    74,    76,    -4,    77,    78,    18,   -91,   -91,   -91,
     -91,   -91
  };

  const signed char
  parser::yydefact_[] =
  {
       0,     0,     0,     0,     1,     3,     0,    15,     4,    10,
       5,     0,    12,    13,     0,     0,     0,     0,     9,     0,
       0,    16,    17,     0,    10,     0,    19,     0,     0,    11,
       7,     0,     0,     0,     0,     0,     0,     0,     0,     0,
      24,    26,    27,    28,    29,    30,     2,     8,     6,     0,
       0,     0,     0,     0,     0,     0,    39,    32,     0,    14,
      25,    23,    21,     3,    72,    75,    76,    60,    61,     0,
       0,    52,     0,    58,    63,    69,     0,    47,     0,    48,
      46,     0,     0,     0,    40,    42,    31,    19,    20,     0,
      39,    68,     0,     0,    54,    55,    56,    51,     0,    73,
      70,    74,    57,     0,    65,    66,    62,     0,     0,     0,
       0,    45,     0,    33,     0,     0,    41,    22,     0,     0,
      67,    36,    53,    59,    64,     0,    44,    49,    50,    34,
      43,     0,     0,     0,     0,     0,    15,    71,    37,    35,
      38,    18
  };

  const signed char
  parser::yypgoto_[] =
  {
     -91,   -91,     9,   -91,    79,   -91,   -91,    83,   -13,   -16,
     -60,    86,    -8,   -91,   -27,   -91,   -90,   -91,   -91,   -91,
     -91,   -91,   -10,   -30,   -91,   -91,   -18,   -91,   -91,   -91,
     -51,   -91,   -91,   -64,   -91,    58,     3,   -91,   -91,   -91,
     -91,   -91,    72
  };

  const unsigned char
  parser::yydefgoto_[] =
  {
       0,     2,     7,     8,    10,    48,    11,    18,    15,    28,
      16,    21,    32,    88,    39,    61,    40,    41,    57,    42,
     134,    43,    83,    84,   116,    44,    78,    79,   111,    45,
      85,    97,    98,    71,   102,    72,    73,   106,   107,    74,
      91,   100,    75
  };

  const unsigned char
  parser::yytable_[] =
  {
      70,    76,    80,   121,    82,    33,    25,    34,     1,    35,
      36,    58,    37,    60,    64,    65,    66,    77,    92,    67,
      68,    55,    64,    65,    66,    12,    13,    67,    68,    69,
       3,    38,    56,    14,   122,   135,    62,    69,     4,   123,
      94,    95,    96,   138,    99,    65,    66,    12,    13,     5,
      67,    68,   104,   105,     6,     9,    23,    17,    20,    80,
      19,    24,    30,    26,    46,    31,    27,    50,    51,    81,
      49,    63,    89,   118,    52,    53,   141,    54,   125,   117,
     119,    59,    90,   133,    87,   130,    86,    93,   108,   109,
     110,   113,   127,   112,   114,   115,   120,   126,   128,   129,
     132,    22,   136,   131,   137,   139,   140,    29,     0,    47,
     124,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   103,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   101
  };

  const short
  parser::yycheck_[] =
  {
      51,    52,    53,    93,    55,     9,    19,    11,     3,    13,
      14,    38,    16,    40,    16,    17,    18,    19,    69,    21,
      22,    20,    16,    17,    18,     7,     8,    21,    22,    31,
      16,    35,    31,    15,    98,   125,    49,    31,     0,   103,
      23,    24,    25,   133,    16,    17,    18,     7,     8,    28,
      21,    22,    26,    27,     6,    16,     4,    30,    16,   110,
      29,    16,    28,    31,     5,    16,    33,    32,    31,    16,
      29,    35,    63,    89,    31,    31,   136,    31,    12,    87,
      90,    34,    31,    10,    30,   115,    36,    32,    32,    32,
      30,    28,   110,    32,    32,    30,    32,    28,    28,    28,
      32,    15,    28,    36,    28,    28,    28,    24,    -1,    30,
     107,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    73,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    72
  };

  const signed char
  parser::yystos_[] =
  {
       0,     3,    38,    16,     0,    28,     6,    39,    40,    16,
      41,    43,     7,     8,    15,    45,    47,    30,    44,    29,
      16,    48,    48,     4,    16,    45,    31,    33,    46,    44,
      28,    16,    49,     9,    11,    13,    14,    16,    35,    51,
      53,    54,    56,    58,    62,    66,     5,    41,    42,    29,
      32,    31,    31,    31,    31,    20,    31,    55,    51,    34,
      51,    52,    45,    35,    16,    17,    18,    21,    22,    31,
      67,    70,    72,    73,    76,    79,    67,    19,    63,    64,
      67,    16,    67,    59,    60,    67,    36,    30,    50,    39,
      31,    77,    67,    32,    23,    24,    25,    68,    69,    16,
      78,    79,    71,    72,    26,    27,    74,    75,    32,    32,
      30,    65,    32,    28,    32,    30,    61,    49,    46,    59,
      32,    53,    70,    70,    73,    12,    28,    63,    28,    28,
      60,    36,    32,    10,    57,    53,    28,    28,    53,    28,
      28,    47
  };

  const signed char
  parser::yyr1_[] =
  {
       0,    37,    38,    39,    39,    40,    41,    42,    42,    43,
      44,    44,    45,    45,    46,    47,    47,    47,    48,    49,
      49,    50,    50,    51,    52,    52,    53,    53,    53,    53,
      53,    53,    54,    55,    55,    56,    57,    57,    58,    59,
      59,    60,    61,    61,    62,    63,    64,    64,    65,    65,
      66,    67,    68,    68,    69,    69,    69,    70,    71,    71,
      72,    72,    73,    74,    74,    75,    75,    76,    76,    76,
      76,    77,    77,    78,    78,    79,    79
  };

  const signed char
  parser::yyr2_[] =
  {
       0,     2,     8,     0,     1,     2,     5,     0,     1,     2,
       0,     3,     1,     1,     3,     0,     2,     2,    10,     0,
       4,     0,     2,     2,     0,     1,     1,     1,     1,     1,
       1,     3,     2,     3,     4,     7,     0,     2,     7,     0,
       1,     2,     0,     2,     5,     2,     1,     1,     0,     2,
       5,     2,     0,     2,     1,     1,     1,     2,     0,     2,
       1,     1,     2,     0,     2,     1,     1,     3,     2,     1,
       2,     4,     0,     1,     1,     1,     1
  };




#if YYDEBUG
  const short
  parser::yyrline_[] =
  {
       0,    78,    78,    83,    84,    88,    92,    96,    97,   101,
     105,   106,   110,   111,   115,   120,   121,   122,   126,   130,
     131,   135,   136,   141,   145,   146,   152,   153,   154,   155,
     156,   157,   161,   165,   166,   170,   174,   175,   179,   183,
     184,   188,   192,   193,   197,   201,   205,   206,   210,   211,
     215,   220,   224,   225,   229,   230,   231,   235,   239,   240,
     244,   245,   249,   253,   254,   258,   259,   263,   264,   265,
     266,   270,   271,   275,   276,   280,   281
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
#line 1019 "parser.cpp"

#line 284 "parser.y"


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

  enum { MAX = 8 };
  symbol_kind_type esperados[MAX];
  int n = ctx.expected_tokens(esperados, MAX);
  for (int i = 0; i < n; ++i)
    std::cerr << (i == 0 ? ", se esperaba " : " o ") << nombre(esperados[i]);

  std::cerr << '\n';
}
