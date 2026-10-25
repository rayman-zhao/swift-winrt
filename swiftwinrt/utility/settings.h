#pragma once

namespace swiftwinrt
{
    struct settings_type
    {
        std::set<std::string> input;
        std::set<std::string> reference;

        std::filesystem::path output_folder;
        std::string support;
        bool license{};
        bool brackets{};
        bool verbose{};
        bool log{};
        std::filesystem::path component_folder;
        std::string component_name;
        bool component_prefix{};
        bool component_overwrite{};
        std::string component_lib;
        bool component_opt{};
        bool component_ignore_velocity{};

        std::set<std::string> include;
        std::set<std::string> exclude;

        // Namespace prefixes whose types are projected as @MainActor-isolated (UI-thread-bound
        // metadata, e.g. XAML). WinRT metadata carries no threading contract, so this is a
        // curated policy rather than something derived from the winmd.
        std::set<std::string> main_actor_namespaces;
        // Full names (e.g. "Windows.Foundation.EventHandler") of *generic* delegate declarations
        // from dependency modules that should be shadowed in this module's output with a
        // @MainActor closure flavor. Named delegates get this from main_actor_namespaces; generic
        // delegates live in shared modules (WindowsFoundation) and need an explicit, per-module
        // redeclaration instead.
        std::set<std::string> main_actor_delegates;

        bool is_main_actor_namespace(std::string_view const& ns) const
        {
            for (auto& prefix : main_actor_namespaces)
            {
                if (ns == prefix || (ns.size() > prefix.size() && ns.starts_with(prefix) && ns[prefix.size()] == '.'))
                {
                    return true;
                }
            }
            return false;
        }

        winmd::reader::filter projection_filter;
        winmd::reader::filter component_filter;

        bool fastabi{};
        std::map<winmd::reader::TypeDef, winmd::reader::TypeDef> fastabi_cache;

        std::string get_c_module_name() const { return "CWinRT"; }
    };

    extern settings_type settings;
}
