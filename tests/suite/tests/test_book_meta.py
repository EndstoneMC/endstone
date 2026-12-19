import pytest

from endstone.inventory import BookMeta, WritableBookMeta

EURO = "\u20ac"


def written_book_meta(server):
    return server.item_factory.get_item_meta("minecraft:written_book")


def writable_book_meta(server):
    return server.item_factory.get_item_meta("minecraft:writable_book")


def test_books_get_their_meta_class(server):
    assert type(written_book_meta(server)) is BookMeta
    assert type(writable_book_meta(server)) is WritableBookMeta


def test_page_is_cut_on_character_boundary(server):
    meta = written_book_meta(server)
    meta.add_page(EURO * 86)
    assert meta.get_page(1) == EURO * 85


def test_page_within_limit_is_kept(server):
    meta = written_book_meta(server)
    meta.add_page("a" * 256)
    assert meta.get_page(1) == "a" * 256


def test_title_over_limit_raises_and_keeps_the_title(server):
    meta = written_book_meta(server)
    meta.title = "short"
    with pytest.raises(ValueError, match="limited to 16 bytes"):
        meta.title = EURO * 6
    assert meta.title == "short"


def test_title_at_limit_is_set_and_none_clears_it(server):
    meta = written_book_meta(server)
    meta.title = "a" * 16
    assert meta.title == "a" * 16
    meta.title = None
    assert not meta.has_title


def test_untitled_book_reads_no_title_and_no_author(server):
    meta = written_book_meta(server)
    assert not meta.has_title
    assert not meta.has_author
    assert meta.title is None
    assert meta.author is None


def test_title_and_author_read_back(server):
    meta = written_book_meta(server)
    meta.title = "Title"
    meta.author = "Author"
    assert meta.title == "Title"
    assert meta.author == "Author"


def test_book_without_generation_reads_original(server):
    meta = written_book_meta(server)
    assert not meta.has_generation
    assert meta.generation == BookMeta.Generation.ORIGINAL


def test_original_generation_is_no_generation(server):
    meta = written_book_meta(server)
    meta.generation = BookMeta.Generation.ORIGINAL
    assert not meta.has_generation
    assert meta.generation == BookMeta.Generation.ORIGINAL


def test_generation_reads_back_and_none_clears_it(server):
    meta = written_book_meta(server)
    meta.generation = BookMeta.Generation.COPY_OF_COPY
    assert meta.has_generation
    assert meta.generation == BookMeta.Generation.COPY_OF_COPY
    meta.generation = None
    assert not meta.has_generation
    assert meta.generation == BookMeta.Generation.ORIGINAL


def test_set_pages_with_empty_list_removes_the_pages(server):
    meta = written_book_meta(server)
    meta.pages = ["page"] * 2
    assert meta.has_pages
    assert not server.item_factory.equals(meta, None)
    meta.pages = []
    assert not meta.has_pages
    assert meta.page_count == 0
    assert server.item_factory.equals(meta, None)


def test_adding_no_pages_leaves_no_page_list(server):
    meta = writable_book_meta(server)
    meta.add_page()
    assert server.item_factory.equals(meta, None)
    meta.add_page("a")
    assert not server.item_factory.equals(meta, None)
    meta.pages = []
    assert server.item_factory.equals(meta, None)


def test_writable_book_keeps_at_most_fifty_pages(server):
    meta = writable_book_meta(server)
    meta.add_page(*["page"] * 60)
    assert meta.page_count == 50
    meta.pages = ["page"] * 70
    assert meta.page_count == 50


def test_written_book_keeps_at_most_fifty_pages(server):
    meta = written_book_meta(server)
    meta.add_page(*["page"] * 60)
    assert meta.page_count == 50


def test_invalid_page_number_raises_value_error(server):
    written = written_book_meta(server)
    with pytest.raises(ValueError, match=r"Invalid page number \(1\)"):
        written.get_page(1)
    with pytest.raises(ValueError, match=r"Invalid page number \(1/0\)"):
        written.set_page(1, "a")
    written.add_page("a")
    with pytest.raises(ValueError, match=r"Invalid page number \(0\)"):
        written.get_page(0)
    with pytest.raises(ValueError, match=r"Invalid page number \(2/1\)"):
        written.set_page(2, "a")

    writable = writable_book_meta(server)
    with pytest.raises(ValueError):
        writable.get_page(1)
    with pytest.raises(ValueError):
        writable.set_page(1, "a")


def test_set_page_replaces_and_cuts_the_text(server):
    meta = writable_book_meta(server)
    meta.add_page("a")
    meta.set_page(1, "b" * 300)
    assert meta.get_page(1) == "b" * 256


def test_writable_books_compare_their_pages(server):
    equals = server.item_factory.equals
    none = writable_book_meta(server)
    first = writable_book_meta(server)
    second = writable_book_meta(server)
    first.add_page("a")
    second.add_page("a")
    assert equals(first, second)
    second.add_page("b")
    assert not equals(first, second)
    assert not equals(first, none)
    assert not equals(none, first)
    assert equals(none, writable_book_meta(server))


def test_written_books_compare_every_field(server):
    equals = server.item_factory.equals
    a = written_book_meta(server)
    b = written_book_meta(server)
    assert equals(a, b)
    a.title = "t"
    assert not equals(a, b)
    b.title = "t"
    assert equals(a, b)
    a.author = "x"
    assert not equals(a, b)
    b.author = "x"
    a.generation = BookMeta.Generation.COPY_OF_ORIGINAL
    assert not equals(a, b)
    b.generation = BookMeta.Generation.COPY_OF_ORIGINAL
    a.add_page("p")
    assert not equals(a, b)
    b.add_page("p")
    assert equals(a, b)


def test_written_and_writable_books_are_equal_only_when_the_book_part_is_empty(server):
    equals = server.item_factory.equals
    written = written_book_meta(server)
    writable = writable_book_meta(server)
    assert equals(written, writable)
    assert equals(writable, written)

    writable.add_page("a")
    assert not equals(written, writable)
    assert not equals(writable, written)

    writable.pages = []
    written.title = "t"
    assert not equals(written, writable)
    assert not equals(writable, written)


def test_empty_writable_book_differs_from_a_written_book_with_author(server):
    equals = server.item_factory.equals
    written = written_book_meta(server)
    writable = writable_book_meta(server)
    written.author = "x"
    assert not equals(written, writable)
    assert not equals(writable, written)


def test_copying_between_book_types_keeps_the_pages(server):
    written = written_book_meta(server)
    written.add_page("a", "b")
    written.title = "t"
    writable = server.item_factory.as_meta_for(written, "minecraft:writable_book")
    assert type(writable) is WritableBookMeta
    assert writable.pages == ["a", "b"]

    back = server.item_factory.as_meta_for(writable, "minecraft:written_book")
    assert type(back) is BookMeta
    assert back.pages == ["a", "b"]
    assert not back.has_title


def test_copying_a_book_without_pages_leaves_no_page_list(server):
    written = written_book_meta(server)
    writable = server.item_factory.as_meta_for(written, "minecraft:writable_book")
    assert server.item_factory.equals(writable, None)
    back = server.item_factory.as_meta_for(writable, "minecraft:written_book")
    assert server.item_factory.equals(back, None)


def test_copying_a_written_book_keeps_every_field(server):
    written = written_book_meta(server)
    written.title = "t"
    written.author = "x"
    written.generation = BookMeta.Generation.COPY_OF_COPY
    written.add_page("p")
    copy = server.item_factory.as_meta_for(written, "minecraft:written_book")
    assert server.item_factory.equals(copy, written)
    assert copy.generation == BookMeta.Generation.COPY_OF_COPY


def test_written_and_writable_books_compare_their_common_fields(server):
    equals = server.item_factory.equals
    written = written_book_meta(server)
    writable = writable_book_meta(server)
    assert equals(written, writable)
    written.display_name = "name"
    assert not equals(written, writable)
    assert not equals(writable, written)
    writable.display_name = "name"
    assert equals(written, writable)
    writable.repair_cost = 3
    assert not equals(written, writable)
    assert not equals(writable, written)


def test_writable_book_copies_common_fields_from_a_written_book(server):
    written = written_book_meta(server)
    written.display_name = "name"
    written.lore = ["a", "b"]
    written.repair_cost = 2
    written.damage = 5
    written.is_unbreakable = True
    writable = server.item_factory.as_meta_for(written, "minecraft:writable_book")
    assert writable.display_name == "name"
    assert writable.lore == ["a", "b"]
    assert writable.repair_cost == 2
    assert writable.damage == 5
    assert writable.is_unbreakable
    assert server.item_factory.equals(written, writable)
