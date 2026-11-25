# ChatGPT plan sign-in ("Continue with ChatGPT") - unit tests of the auth core.
#
# Included from tests/CMakeLists.txt. Every target compiles only the module it
# tests; none needs the network or a ChatGPT account.

find_package(Qt6 REQUIRED COMPONENTS Core Network Test)

if(WIN32)
    get_target_property(_cg_qt_core_loc Qt6::Core LOCATION)
    get_filename_component(_cg_qt_bin_dir "${_cg_qt_core_loc}" DIRECTORY)
endif()

# Ship the Qt bin dir on PATH so ctest finds the Qt DLLs under a minimal-env runner.
function(chatgpt_auth_test_env test_name)
    if(WIN32)
        set_tests_properties(${test_name} PROPERTIES
            ENVIRONMENT "PATH=${_cg_qt_bin_dir};$ENV{PATH}")
    endif()
endfunction()

# -----------------------------------------------------------------------------
# test_chatgpt_oauth - PKCE (RFC 7636 App. B), authorize URL, callback judging,
# token/refresh/revoke bodies, token responses, refresh error classes. Pure Core.
# -----------------------------------------------------------------------------
add_executable(test_chatgpt_oauth
    test_chatgpt_oauth.cpp
    ../src/ai/ChatGptOAuth.cpp
)
target_link_libraries(test_chatgpt_oauth PRIVATE Qt6::Core Qt6::Test)
add_test(NAME ChatGptOAuth COMMAND test_chatgpt_oauth)
chatgpt_auth_test_env(ChatGptOAuth)

# -----------------------------------------------------------------------------
# test_jwt_verify - RS256 (RFC 7515 App. A.2), JWKS, PKCS#1 DER, key selection
# and ID-token claims. Windows CNG / macOS Security.framework for the signature.
# -----------------------------------------------------------------------------
add_executable(test_jwt_verify
    test_jwt_verify.cpp
    ../src/ai/JwtVerify.cpp
)
target_link_libraries(test_jwt_verify PRIVATE Qt6::Core Qt6::Test)
if(WIN32)
    target_link_libraries(test_jwt_verify PRIVATE bcrypt)
elseif(APPLE)
    target_link_libraries(test_jwt_verify PRIVATE "-framework Security" "-framework CoreFoundation")
endif()
add_test(NAME JwtVerify COMMAND test_jwt_verify)
chatgpt_auth_test_env(JwtVerify)

# -----------------------------------------------------------------------------
# test_chatgpt_loopback - the 127.0.0.1 redirect listener with real sockets.
# -----------------------------------------------------------------------------
add_executable(test_chatgpt_loopback
    test_chatgpt_loopback.cpp
    ../src/ai/ChatGptLoopbackServer.cpp
    ../src/ai/ChatGptOAuth.cpp
)
target_link_libraries(test_chatgpt_loopback PRIVATE Qt6::Core Qt6::Network Qt6::Test)
add_test(NAME ChatGptLoopback COMMAND test_chatgpt_loopback)
chatgpt_auth_test_env(ChatGptLoopback)

# -----------------------------------------------------------------------------
# test_secure_token_store - DPAPI round trip, atomic save/load, wipe (Windows only;
# other systems keep the session in memory and have nothing to test here).
# -----------------------------------------------------------------------------
if(WIN32)
    add_executable(test_secure_token_store
        test_secure_token_store.cpp
        ../src/ai/SecureTokenStore.cpp
        ../src/AppPaths.cpp
    )
    target_link_libraries(test_secure_token_store PRIVATE Qt6::Core Qt6::Test crypt32)
    add_test(NAME SecureTokenStore COMMAND test_secure_token_store)
    chatgpt_auth_test_env(SecureTokenStore)
endif()

# -----------------------------------------------------------------------------
# test_chatgpt_usage_counter - this app's own per-account request/token counts.
# -----------------------------------------------------------------------------
add_executable(test_chatgpt_usage_counter
    test_chatgpt_usage_counter.cpp
    ../src/ai/ChatGptUsageCounter.cpp
)
target_link_libraries(test_chatgpt_usage_counter PRIVATE Qt6::Core Qt6::Test)
add_test(NAME ChatGptUsageCounter COMMAND test_chatgpt_usage_counter)
chatgpt_auth_test_env(ChatGptUsageCounter)
