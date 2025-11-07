import pymysql


class MySQL:
    def __init__(self, pool: pymysql.Connection):
        self.pool = pool

    def get_connection(self) -> pymysql.Connection:
        return self.pool

    def ping(self) -> bool:
        try:
            with self.pool.cursor() as cur:
                cur.execute("SELECT 1")
            return True
        except pymysql.MySQLError:
            return False

    def execute_query(self, query: str, params: tuple = ()):
        with self.pool.acquire() as conn:
            with conn.cursor(pymysql.cursors.DictCursor) as cur:
                cur.execute(query, params)
                result = cur.fetchall()
                return result


def init_mysql_pool(settings):
    host = (
        settings.mysql_url.split("//")[1].split(":")[0]
        if "://" in settings.mysql_url
        else settings.mysql_url
    )

    pool = pymysql.Connection(
        host=host,
        user=settings.mysql_username,
        password=settings.mysql_password,
        db=settings.mysql_db_name,
        port=settings.mysql_port,
        cursorclass=pymysql.cursors.DictCursor,
        autocommit=True,
    )
    return pool


def close_mysql_pool(pool: pymysql.Connection):
    pool.close()
    pool.wait_closed()
