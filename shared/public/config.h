/* Copyright (c) 2024 Julian Benda
 *
 * This file is part of inkCPP which is released under MIT license.
 * See file LICENSE.txt or go to
 * https://github.com/JBenda/inkcpp for full license details.
 */
#pragma once

// The UE build process will define INKCPP_API
#ifdef INKCPP_API
#	define INK_ENABLE_UNREAL
#	define INKCPP_NO_RTTI
#	define INKCPP_NO_EXCEPTIONS
#elif defined(INKCPP_BUILD_CLIB)
#	ifndef INKCPP_NO_STD
#		define INK_ENABLE_CSTD
#	endif
#else
#	ifndef INKCPP_NO_STD
#		define INK_ENABLE_STL
#		define INK_ENABLE_CSTD
#	endif
#endif

#ifndef INKCPP_NO_RTTI
#	define INK_ENABLE_RTTI
#endif

#ifndef INKCPP_NO_EXCEPTIONS
#	define INK_ENABLE_EXCEPTIONS
#endif

// Only turn on if you have json.hpp and you want to use it with the compiler
// #define INK_EXPOSE_JSON
/**
 * set limitations which are required to minimize heap allocations.
 * if required you can set them to -x then, the system will use dynamic
 * allocation for this type, with an initial size of x.
 * Each can be set from the build, e.g. -DINKCPP_LIMIT_THREAD_DEPTH=16, without editing this file.
 */
namespace ink::config
{
/** amount of global variables in the script. */
#ifndef INKCPP_LIMIT_GLOBAL_VARIABLES
#	define INKCPP_LIMIT_GLOBAL_VARIABLES -50
#endif
constexpr int limitGlobalVariables         = INKCPP_LIMIT_GLOBAL_VARIABLES;
/** amount of simustanly registerd variable observers. */
#ifndef INKCPP_LIMIT_GLOBAL_VARIABLE_OBSERVERS
#	define INKCPP_LIMIT_GLOBAL_VARIABLE_OBSERVERS -10
#endif
constexpr int limitGlobalVariableObservers = INKCPP_LIMIT_GLOBAL_VARIABLE_OBSERVERS;
/** maximum amount of tunnel/choice inception. */
#ifndef INKCPP_LIMIT_THREAD_DEPTH
#	define INKCPP_LIMIT_THREAD_DEPTH -10
#endif
constexpr int limitThreadDepth             = INKCPP_LIMIT_THREAD_DEPTH;
/** maximum size of the evaluation stack.
 * Each operation inside an expression needs at least 3 slots.
 * Also string building for choices with @c [] syntax will use the stack.
 */
#ifndef INKCPP_LIMIT_EVAL_STACK_DEPTH
#	define INKCPP_LIMIT_EVAL_STACK_DEPTH -20
#endif
constexpr int limitEvalStackDepth          = INKCPP_LIMIT_EVAL_STACK_DEPTH;
/** maximum number of cascaded nodes.
 * beside stitches and knots, choices are also containers.
 */
#ifndef INKCPP_LIMIT_CONTAINER_DEPTH
#	define INKCPP_LIMIT_CONTAINER_DEPTH -20
#endif
constexpr int limitContainerDepth          = INKCPP_LIMIT_CONTAINER_DEPTH;
/** number of lists which can be accessed with get_var
 *  before the story must continue
 * @attention list vars are only valid until the story continuous!
 */
#ifndef INKCPP_LIMIT_EDITABLE_LISTS
#	define INKCPP_LIMIT_EDITABLE_LISTS -5
#endif
constexpr int limitEditableLists           = INKCPP_LIMIT_EDITABLE_LISTS;
/** number of simultaneous active tags. */
#ifndef INKCPP_LIMIT_ACTIVE_TAGS
#	define INKCPP_LIMIT_ACTIVE_TAGS -10
#endif
constexpr int limitActiveTags              = INKCPP_LIMIT_ACTIVE_TAGS;
/** temporary variables and call stack. */
#ifndef INKCPP_LIMIT_RUNTIME_STACK
#	define INKCPP_LIMIT_RUNTIME_STACK -20
#endif
constexpr int limitRuntimeStack            = INKCPP_LIMIT_RUNTIME_STACK;
/** references and call stack. */
#ifndef INKCPP_LIMIT_REFERENCE_STACK
#	define INKCPP_LIMIT_REFERENCE_STACK -20
#endif
constexpr int limitReferenceStack          = INKCPP_LIMIT_REFERENCE_STACK;
/** max number of elements in one output (a string is one element). */
#ifndef INKCPP_LIMIT_OUTPUT_SIZE
#	define INKCPP_LIMIT_OUTPUT_SIZE -100
#endif
constexpr int limitOutputSize              = INKCPP_LIMIT_OUTPUT_SIZE;
/** maximum number of text fragments between choices. */
#ifndef INKCPP_LIMIT_STRING_TABLE
#	define INKCPP_LIMIT_STRING_TABLE -100
#endif
constexpr int limitStringTable             = INKCPP_LIMIT_STRING_TABLE;
/** max number of choices per choice. */
#ifndef INKCPP_MAX_CHOICES
#	define INKCPP_MAX_CHOICES -10
#endif
constexpr int maxChoices                   = INKCPP_MAX_CHOICES;
/** max number of list types, and there total amount of flags. */
#ifndef INKCPP_MAX_LIST_TYPES
#	define INKCPP_MAX_LIST_TYPES -20
#endif
constexpr int maxListTypes                 = INKCPP_MAX_LIST_TYPES;
/** maximum number of defined list flags. */
#ifndef INKCPP_MAX_FLAGS
#	define INKCPP_MAX_FLAGS -200
#endif
constexpr int maxFlags                     = INKCPP_MAX_FLAGS;
/** number of max initialized lists. */
#ifndef INKCPP_MAX_LISTS
#	define INKCPP_MAX_LISTS -50
#endif
constexpr int maxLists                     = INKCPP_MAX_LISTS;
/** max number of arguments for external functions (dynamic not possible). */
#ifndef INKCPP_MAX_ARRAY_CALL_ARITY
#	define INKCPP_MAX_ARRAY_CALL_ARITY 10
#endif
constexpr int maxArrayCallArity            = INKCPP_MAX_ARRAY_CALL_ARITY;

/** Staistiac data for different game elements.
 * use this to set you config settings appropriate to your scenario or just to get some insight.
 */
namespace statistics
{
	/** Statistic data for an container data type. */
	struct container {
		int capacity; /**< current capacity of the container. This does typicall only inceares over the
		                 runtime. */
		int size;     /**< current size aka activly used elements inside the container. */
	};

	/** Statistics for managed lists, including static and dynamic enties. */
	struct list_table {
		container editable_lists; /**< based on @ref ink::config::limitEditableLists */
		container list_types;     /**< based on @ref ink::config::maxListTypes */
		container flags;          /**< based on @ref ink::config::maxFlags */
		container lists;          /**< based on @ref ink::config::maxLists */
	};

	/** Statistiacs to managed strings, which are build at runtime. */
	struct string_table {
		container string_refs; /**< based on @ref limitStringTable */
	};

	/** Stastics for state managed for one runtime. */
	struct global {
		container  variables;           /**< based on @ref ink::config::limitGlobalVariables */
		container  variables_observers; /**< based on @ref ink::config::limitGlobalVariableObservers */
		list_table lists;               /**< Staistics for all lists associated with this runtime. */
		string_table strings;           /**< Staistics for all strings associtade with this runtime. */
	};

	/** Stastics for state managed for one thread inside a runtime. */
	struct runner {
		container threads;           /**< based on @ref ink::config::limitThreadDepth */
		container evaluation_stack;  /**< based on @ref ink::config::limitEvalStackDepth */
		container container_stack;   /**< based on @ref ink::config::limitContainerDepth */
		container active_tags;       /**< based on @ref ink::config::limitActiveTags */
		container runtime_stack;     /**< based on @ref ink::config::limitContainerDepth  */
		container runtime_ref_stack; /**< based on @ref ink::config::limitReferenceStack */
		container output;            /**< based on @ref ink::config::limitOutputSize */
		container choices;           /**< based on @ref ink::config::limitContainerDepth */
	};
} // namespace statistics
} // namespace ink::config
