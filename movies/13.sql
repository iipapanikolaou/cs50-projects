WITH kevin_bacon AS (
    SELECT id
    FROM people
    WHERE name = 'Kevin Bacon'
        AND birth = 1958
),
kevin_movies AS (
    SELECT movie_id
    FROM stars
    WHERE person_id = (
            SELECT id
            FROM kevin_bacon
        )
),
co_stars AS (
    SELECT DISTINCT person_id
    FROM stars
    WHERE movie_id IN (
            SELECT movie_id
            FROM kevin_movies
        )
        AND person_id != (
            SELECT id
            FROM kevin_bacon
        )
)
SELECT name
FROM people
WHERE id IN (
        SELECT person_id
        FROM co_stars
    );
