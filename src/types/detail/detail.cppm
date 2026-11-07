/**
 * Library-internal shared definitions.
 *
 * The data.detail module aggregates the internal partitions that other
 * library modules share. It is not part of the public, documented API;
 * consumers never import it.
 */
export module data.detail;

export import :lazy_description;
export import :diagnostics;
